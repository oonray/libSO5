#include "so5_err.h"
#include <mongoose/mongoose.h>
#include <so5.h>
#include <so5_flags.h>
#include <so5_handlers.h>

_inline(static bool)
so5_is_buffering(so5_mgr *mgr){
    if(mgr==NULL) so5_ret_err(mgr,EINVAL);

    so5_pkt_init(mgr);
    size_t *len = &mgr->client.io->len;

    if(mgr->state.handshake)
        if(*len < SO5_LEN_HS) so5_ret_err(mgr,ENOBUFS);

    if(mgr->state.request){
        if(*len < SO5_LEN_REQ) so5_ret_err(mgr,ENOBUFS);

        switch(mgr->target.atype){
            case SO5_ATYP_IPV4:
                if(*len < SO5_LEN_IPV4) so5_ret_err(mgr,ENOBUFS);
            case SO5_ATYP_IPV6:
                if(*len < SO5_LEN_IPV6) so5_ret_err(mgr,ENOBUFS);
            case SO5_ATYP_DOMAIN:
                if(*len < SO5_LEN_DOMAIN(pkt)) so5_ret_err(mgr,ENOBUFS);
            default:
                so5_ret_err(mgr, EINVAL);
        }
    }
    return false;
}

_inline(static bool)
so5_drain(so5_mgr *const mgr){
    if(!so5_chk_mgr(mgr)) return 0;

    if(mgr->target.con!=NULL){
        mgr->target.con->is_draining = 1;
        mgr->target.con->fn_data = NULL;
    }

    mgr->client.con->is_draining = 1;
    mgr->client.con->fn_data = NULL;
    return 1;
};

_inline(void)
so5_kill(so5_mgr *const mgr){
    if(!so5_chk_mgr(mgr)) return;
    so5_drain(mgr);
    *(bool *) mgr->client.con->fn_data = true; //kill event loop
    free(mgr);
}

_inline(static bool)
so5_set_state(so5_mgr *const mgr, const so5_mgr_state_f flag){
    if(!so5_chk_mgr(mgr)) goto inval;
    if(flag < SO5_ST_NONE
       || (flag > SO5_ST_EST && flag < SO5_ST_ERR)
       || (flag > SO5_ST_ERR)){
            mgr->state.bflag = SO5_ST_ERR;
            goto inval;
       }

    mgr->state.bflag = flag;
    return true;
inval:
    so5_ret_err(mgr,EINVAL)
};


_inline(int)
so5_handshake(so5_mgr *const mgr){
    if(!so5_chk_mgr(mgr)) goto inval;

    so5_pkt_init(mgr);

    if(!so5_chk_version(pkt)) goto ver;
    if(not(so5_is_buffering(mgr))) goto cont;

    int auth = SO5_HS_FAIL;
    if((auth=so5_chk_auth(pkt)) <= 0 ) goto rsp;

   if(so5_respond_client(mgr,auth) <= 0) goto rsp;
   if(so5_set_state(mgr,SO5_ST_REQ)) goto error;

   so5_return_inval(mgr,SO5_ST_REQ);
   so5_return_buf(mgr);
cont:
   so5_return_est(mgr, SO5_ST_NONE);
   goto buf;
ver:
    mgr->client.con->is_draining = 1;
    so5_return_est(mgr, SO5_ST_NONE);
    goto error;
rsp:
    so5_respond_client(mgr,SO5_RSP_CMD_NOT_SUPPORTED);
    mgr->state.handshake=0;
    so5_ret_err(mgr,EACCES);

}

_inline(int)
so5_request(so5_mgr *const mgr){
    if(!so5_chk_mgr(mgr)) goto inval;

    so5_pkt_init(mgr);

    if(mgr->client.io->len < 8) goto buf;
    if(pkt->request.version != SO5_VERSION) goto inval;
    if(pkt->request.cmd != SO5_CONNECT) goto inval;

    mgr->target.atype = pkt->request.atyp;

    int addr_len = so5_get_len(pkt);
    if (mgr->client.io->len < (size_t) (4+addr_len)) goto buf;

    so5_request_tail_t *tail = &pkt->request.tail;
    switch(pkt->request.atyp){
        case SO5_ATYP_IPV4:
            so5_log_info("IPV4");
            snprintf(mgr->target.addr, sizeof(mgr->target.addr),
                     "tcp://%d.%d.%d.%d:%d",
                     tail->bnd[0] , tail->bnd[1],
                     tail->bnd[2] , tail->bnd[3],
                     SO5_BND_PORT_NTI(tail->bnd+3));
            break;
        case SO5_ATYP_IPV6:
            so5_log_info("IPV6");
            snprintf(mgr->target.addr, sizeof(mgr->target.addr),
                     "tcp://[%x:%x:%x:%x:%x:%x:%x:%x]:%d",
                     tail->bnd[4]<< 8 | tail->bnd[5],
                     tail->bnd[6]<< 8 | tail->bnd[7],
                     tail->bnd[8]<< 8 | tail->bnd[9],
                     tail->bnd[10]<< 8 | tail->bnd[11],
                     tail->bnd[12]<< 8 | tail->bnd[13],
                     tail->bnd[14]<< 8 | tail->bnd[15],
                     tail->bnd[16]<< 8 | tail->bnd[17],
                     tail->bnd[18]<< 8 | tail->bnd[19],
                     SO5_BND_PORT_NTI(tail->bnd+19));
            break;
        case SO5_ATYP_DOMAIN:
            so5_log_info("Domain");
            snprintf(mgr->target.addr, sizeof(mgr->target.addr),
                 "tcp://%s:%d",
                 tail->bnd+1,
                 SO5_BND_PORT_NTI(tail->bnd+addr_len));
            break;
        default:
            if(!so5_respond_client(mgr, SO5_RSP_ADDR_NOT_SUPPORTED)) goto error;
            so5_error(mgr,"ADDR not suported");
            goto inval;
    }

    mgr->state.request=0;
    mgr->state.connect=1;
    so5_return_buf(mgr);
}

_inline(int)
so5_connect(so5_mgr *const mgr){
    if(!so5_chk_mgr(mgr)) goto inval;

    so5_log_info("Connect");

    if((mgr->target.con = mg_connect(
                mgr->client.con->mgr,
                mgr->target.addr,
                &target_handler, mgr))
            ==NULL) goto con;

   if(so5_set_state(mgr,SO5_ST_EST)) goto error;
   so5_return_inval(mgr);
con:
    so5_respond_client(mgr,SO5_RSP_CONN_REFUSED);
    mg_error(mgr->client.con,"Could not connect to %s",mgr->target.addr);
    so5_ret_err(mgr,ENOTCONN);
}

_inline(int)
so5_exchange(so5_mgr *const mgr, bool target){
    if(!so5_chk_mgr(mgr)) goto inval;
    if(mgr->target.con == NULL
       || mgr->client.con == NULL) goto inval;

    if(target){
        if(!mg_send(mgr->client.con,
                        mgr->target.io->buf,
                        mgr->target.io->len)) goto send;
    }

    if(!mg_send(mgr->target.con,
                mgr->client.io->buf,
                mgr->client.io->len)) goto send;

    so5_return_inval(mgr);
send:
    so5_ret_err(mgr,EIO); //returns
    goto error; //LSP keeps yelling
}

_inline(int)
so5_read(so5_mgr * const mgr, bool target){
    if(mgr==NULL) goto inval;
    if(!mgr->state.established && target) goto inval;
    mgr->err = 0;

    while(!mgr->state.established){
        if(mgr->err == ENOBUFS
           || mgr->err == ~ENOBUFS) goto buf;
        if(mgr->err > 0 ) goto error;

        if(mgr->state.handshake)
            if(not(mgr->err = so5_handshake(mgr)))
                goto er;

        if(mgr->state.request)
            if(not(mgr->err = so5_request(mgr)))
                goto er;

        if(mgr->state.connect)
            if(not(mgr->err = so5_connect(mgr)))
                goto er;
    }

    if(!so5_respond_client(mgr, SO5_RSP_SUCCESS)) goto error;

    if(!mgr->state.established) goto error;
    so5_log_info("Exchange");
    if(!so5_exchange(mgr, target)) goto error;

    so5_return_er(mgr);
}

void
client_handler(struct mg_connection *clt, int ev, void* ev_data){
    so5_mgr *mgr = clt->fn_data;

    switch(ev){
      case MG_EV_OPEN:
          so5_mgr_init(clt,mgr);
          return;
      case MG_EV_ERROR:
          so5_log_error(mgr,ev_data,"Client error");
          return;
      case MG_EV_READ:
          if(mnlt(mgr,so5_read(mgr, SO5_CLIENT)))
                so5_error(mgr,"Read Error");
          return;
      case MG_EV_CLOSE:
          if(!so5_drain(mgr)) goto err;
          free(mgr);
          return;
    }
err:
    so5_kill(mgr);
    return;
}

void
target_handler(struct mg_connection *tgt, int ev, void* ev_data){
    so5_mgr *mgr = tgt->fn_data;
    switch(ev){
      case MG_EV_OPEN:
          mgr->target.con = tgt;
          mgr->target.io = &tgt->recv;
          return;
      case MG_EV_ERROR:
          so5_log_error(mgr,ev_data,"Target error");
          return;
      case MG_EV_READ:
          if(!so5_read(mgr,SO5_TARGET))
              so5_error(mgr,"Target error: could not read");
          return;
    }
}


