#ifndef _so5_err_h
#define _so5_err_h

#ifndef not
#define not(EXP) (EXP) <= false
#define nlt(EXP) (EXP) < false
#define mnlt(mgr,EXP) (EXP) <= false && (mgr->err!=~ENOBUFS)
#else
#error __file___ "(" __LINE__ "):" "Not is already defined, you need to edit the source my firend!"
#endif

#ifndef DEBUG
#define _inline(type) __attribute((always_inline)) inline type
#else
#define _inline(type) type
#endif

#define so5_pkt_init(MGR)\
    so5_log_info("%s",__FUNCTION__);\
    so5_pkt_t *pkt = (so5_pkt_t *)mgr->client.io->buf;

#define so5_error(MGR,M, ...) \
    {if((MGR)->err < 0) (MGR)->err = ~(MGR)->err; \
     mg_error((MGR)->client.con,\
              M "%s",##__VA_ARGS__,\
              strerror(mgr->err));\
              (MGR)->err=0;}

#ifdef DEBUG
#define so5_log_info(M, ...) \
    mg_log("%s:%d (%s) "M" ",\
            __FILE__,__LINE__,__func__,\
            ##__VA_ARGS__)
#else
#define log_info(M,...)
#endif

#define so5_log_error(MGR,EV_DATA,M, ...) \
        {mg_log("%s:%d (%s) "M" %s ",\
           __FILE__,__LINE__,__func__,\
           ##__VA_ARGS__,(char *)EV_DATA);\
           if((MGR)!=NULL) (MGR)->err=0;} \

#define so5_ret(MGR)\
        {if((MGR)!=NULL) (MGR)->err=0;return true;}

#define so5_ret_err(MGR,ERR)\
        { if((MGR)!=NULL) (MGR)->err=~ERR; return ~ERR;}

#define so5_st_err(MGR)\
        { if((MGR)!=NULL) (MGR)->state.bflag = SO5_ST_ERR;\
          so5_ret_err(MGR,EINVAL);}

#define so5_return(MGR,S)\
    so5_set_state(MGR,S);\
    so5_ret(MGR);\
error:\
    so5_set_state(MGR,SO5_ST_NONE);\
    so5_error(MGR,"%s: Error",__func__);\
    return false;

#define so5_return_inval(MGR,S)\
inval:\
    so5_set_state(MGR,SO5_ST_NONE);\
    so5_ret_err(MGR,EINVAL);\
so5_return(MGR,S);

#define so5_return_buf(MGR)\
buf:\
  if((MGR)!=NULL) if((MGR)->err!=ENOBUFS) goto error; \
  so5_set_state(MGR,(MGR)->state.bflag); \
  so5_ret_err(MGR,ENOBUFS);


#endif
