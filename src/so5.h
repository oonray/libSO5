#ifndef _so5_h
#define _so5_h
#ifdef __cplusplus
extern "C" {
#endif
#include <mongoose/mongoose.h>
#include <so5_flags.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t version;
    uint8_t message;
}so5_response_handshake_t;

typedef union {
    so5_response_handshake_t hs;
    struct {
        uint8_t version;
        uint8_t response;
        uint8_t rsv;
    };
    uint8_t uar[3];
} so5_response_t;

typedef union {
      struct {
          uint8_t version;
          uint8_t nmethods;
          uint8_t methods[SO5_METHODS_MAX];
      };
      uint8_t uar[258];
}so5_handshake_t;

typedef union {
  uint8_t uar[3];
  struct {
    uint8_t version;
    uint8_t cmd;
    uint8_t rsv;
  };
  so5_response_t as_rsp;
}so5_request_head_t;

typedef union {
   uint8_t uar[2];
   struct{
     uint8_t atyp;
     uint8_t *bnd;
   };
}so5_request_tail_t;

typedef union {
      struct {
            uint8_t version;
            uint8_t cmd;
            uint8_t rsv;
            uint8_t atyp;
            uint8_t *bnd;
      };
      struct{
            so5_request_head_t head;
            so5_request_tail_t tail;
      };
      uint8_t *uar;
} so5_request_t;

typedef union {
      so5_request_t request;
      so5_response_t response;
      so5_handshake_t handshake;
      uint8_t *ptr;
}so5_pkt_t;

typedef union {
      struct {
          unsigned established:1;
          unsigned connect:1;
          unsigned request:1;
          unsigned handshake:1;
      };
      unsigned bflag:4;
}so5_mgr_state_t;

typedef struct mg_connection so5_con;
typedef struct mg_iobuf so5_buf;

typedef struct {
    int err;
    so5_mgr_state_t state;
    struct {
        so5_con *con;
        so5_buf *io;
    } client;
    struct {
        uint8_t atype;
        so5_con *con;
        so5_buf *io;
        char addr[SO5_HOST_STR_MAX];
    } target;
}so5_mgr;

bool
so5_chk_rsp(const so5_rsp_f rsp),
so5_get_len(const so5_pkt_t *const pkt),
so5_chk_mgr(const so5_mgr *const mgr),
so5_send(const so5_con *const con,
         const so5_request_head_t *const head,
         const so5_request_tail_t *const tail),
so5_chk_addr_len(const size_t len),
so5_chk_version(const so5_pkt_t *const pkt);

so5_hs_f
so5_chk_auth(const so5_pkt_t *const pkt);

int
so5_mgr_init(so5_con *const con,
             so5_mgr *mgr),
so5_respond_client(so5_mgr *const mgr,
                   const so5_rsp_f rsp),
so5_send_handshake_rsp(const so5_mgr *const mgr);

#ifdef __cplusplus
}
#endif
#endif
