#ifndef _so5_handlers_h
#define _so5_handlers_h
#ifdef __cplusplus
extern "C" {
#endif
#include <mongoose/mongoose.h>
#include <so5_flags.h>
#include <so5.h>

#define SO5_TARGET 1
#define SO5_CLIENT 0


void
client_handler(struct mg_connection *clt,
               int ev, void* ev_data),
target_handler(struct mg_connection *tgt,
               int ev, void* ev_data);

int
so5_read(so5_mgr* const mgr, bool target),
so5_connect(so5_mgr* const mgr),
so5_request(so5_mgr* const mgr),
so5_exchange(so5_mgr* const mgr,bool target),
so5_handshake(so5_mgr* const mgr);

#ifdef __cplusplus
}
#endif
#endif
