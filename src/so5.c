#include <mongoose/mongoose.h>
#include <sched.h>
#include <so5_flags.h>
#include <so5.h>
#include <stdint.h>

#define SO5_RSP_MIN 0
#define SO5_RSP_MAX 8

_inline(int)
so5_respond_client(so5_mgr *const mgr, const so5_rsp_f rsp){
    if(!so5_chk_mgr(mgr)
        || !so5_chk_rsp(rsp)) goto inval;

    so5_pkt_init(mgr);
    if(!so5_chk_version(pkt)) goto inval;

    so5_request_head_t head = {{SO5_VERSION,rsp,0}};
    if(mgr->state.handshake)
        if(not(so5_send(mgr->client.con,&head,&pkt->request.tail)))
             goto error;

    if(not(so5_send(mgr->client.con,&head,&pkt->request.tail)))
         goto error;

    so5_ret_inval(mgr);
}

_inline(bool)
so5_send(
        const so5_con *const con,
        const so5_request_head_t *const head,
        const so5_request_tail_t *const tail){
    if(con==NULL
      || head == NULL) return false;


    if(!mg_send((struct mg_connection*)con,
                head,sizeof(head->uar))) return false;

    if(tail!=NULL){
        if(!mg_send((struct mg_connection*)con,
                    tail,
                    sizeof(tail->uar))) return false;

        mg_iobuf_del((struct mg_iobuf *)&con->recv, 0,
                        SO5_ILEN_PKT(head->uar)
                        + SO5_ILEN_PKT(tail->uar));
    }
    return true;
}

_inline(int)
so5_mgr_init(so5_con *const con, so5_mgr *mgr){
      if(con == NULL
         || mgr == NULL) 
          so5_ret_err(mgr,EINVAL);

      mgr = con->fn_data;
      con->fn_data = calloc(1, sizeof(so5_mgr));
      if(con->fn_data==NULL)
          so5_ret_err(mgr, errno);

      mgr->client.con = con;
      mgr->client.io = &con->recv;
      mgr->state.handshake = 1;
      so5_ret(mgr);
}

_inline(bool)
so5_chk_version(const so5_pkt_t *const pkt){
    so5_log_info("CHK: version");
    if(pkt==NULL) return false;
    if(pkt->request.head.version != SO5_VERSION) return false;
    return true;
}

_inline(bool)
 so5_get_len(const so5_pkt_t *const pkt){
     if(pkt==NULL) return -1;
     return pkt->request.tail.atyp==SO5_ATYP_IPV4 ? SO5_LEN_IPV4  :
            pkt->request.tail.atyp==SO5_ATYP_IPV6 ? SO5_LEN_IPV6  :
                                          SO5_LEN_DOMAIN(pkt);
}

_inline(bool)
so5_chk_rsp(const so5_rsp_f rsp){
    so5_log_info("CHK: rsp");
    return rsp < SO5_RSP_MIN   ?0:
              rsp > SO5_RSP_MAX?0:1;
}

_inline(bool)
so5_chk_mgr(const so5_mgr *const mgr){
    so5_log_info("CHK: mgr");
    if(mgr==NULL) return false;
    if(mgr->client.con==NULL) return false;
    return true;
}

_inline(bool)
so5_chk_addr_len(const size_t len){
    if(len>SO5_HOST_STR_MAX) return false;
    return true;
}

_inline(so5_hs_f) //bool
so5_chk_auth(const so5_pkt_t *const pkt){
    if(pkt==NULL) return false;
    for(int i=0;i < pkt->handshake.nmethods;i++){
        switch(pkt->handshake.methods[i]){
            case SO5_NOAUTH:
                return SO5_NOAUTH;
            break;
        }
    }
    return false;
}

