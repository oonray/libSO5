#ifndef _so5_flags_h
#define _so5_flags_h
#include <stdint.h>
#include <stdbool.h>

#ifndef so5
#define so5 so5
#else
#error __file___ "(" __LINE__ "):" "I have no idea how you managed this"
#endif

#ifndef SO5
#define SO5 SO5
#else
#error __file___ "(" __LINE__ "):" "I have no idea how you managed this"
#endif

typedef enum {
    SO5_BIND        =2,
    SO5_CONNECT     =1,
    SO5_ASSOCIATE   =3
} so5_cmd_f;

typedef enum {
    SO5_HANDSHAKE   = 0,
    SO5_REQUEST     = 2,
    SO5_ESTABLISHED = 4,
}so5_state_f;

typedef enum {
    SO5_NOAUTH      = 0,
    SO5_GSSAPI      = 1,
    SO5_USERPASS    = 2,
    SO5_HS_FAIL     = 0xff,
}so5_hs_f;

typedef enum {
    SO5_IDX_VER     = 0,
    SO5_IDX_CMD     = 1,
    SO5_IDX_NMET    = 1,
    SO5_IDX_RES     = 2,
    SO5_IDX_MET     = 2,
    SO5_IDX_ATYP    = 3,
}so5_req_idx_f;

typedef enum {
    SO5_ST_NONE     = 0,
    SO5_ST_HS       = 1,
    SO5_ST_REQ      = 2,
    SO5_ST_CON      = 4,
    SO5_ST_EST      = 8,
    SO5_ST_ERR      = 15,
}so5_mgr_state_f;

typedef enum {
    SO5_RSP_SUCCESS             = 0,
    SO5_RSP_FAILURE             = 1,
    SO5_RSP_NOT_ALLOWED         = 2,
    SO5_RSP_NET_UNREACHABLE     = 3,
    SO5_RSP_HOST_UNREACHABLE    = 4,
    SO5_RSP_CONN_REFUSED        = 5,
    SO5_RSP_TTL_EXPIRED         = 6,
    SO5_RSP_CMD_NOT_SUPPORTED   = 7,
    SO5_RSP_ADDR_NOT_SUPPORTED  = 8,
    SO5_RSP_MAX                 = 8,
} so5_rsp_f;

#define SO5_VERSION 5
#define SO5_METHODS_MAX 255
#define SO5_HOST_STR_MAX 1024

#define SO5_ATYP_IPV4 1
#define SO5_ATYP_IPV6 4
#define SO5_ATYP_DOMAIN 3

#define SO5_MLEN_PKT(PKT) sizeof((PKT))
#define SO5_ILEN_PKT(PKT) SO5_MLEN_PKT(PKT)/sizeof(uint8_t)

#define SO5_LEN_HS 2
#define SO5_LEN_RSP 3
#define SO5_LEN_REQ 6
#define SO5_LEN_IPV4 4
#define SO5_LEN_IPV6 16

#define SO5_LEN_DOMAIN(PKT) (PKT)->request.tail.bnd[0]
#define SO5_BND_ADDR(PKT) ((PKT)->request.tail.bnd+1)
#define SO5_BND_PORT(PKT) ((PKT)->request.tail.bnd+SO5_LEN_DOMAIN(PKT))
#define SO5_BND_PORT_NTI(PT) ((PT)[0]<<8 | (PT)[1])

#include <so5_err.h>

#endif

