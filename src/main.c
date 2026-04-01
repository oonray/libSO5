#include <mongoose/mongoose.h>
#include <so5.h>
#include <stdint.h>
#include <so5_handlers.h>

int main(void){
    static const char * addr = "tcp://0.0.0.0:1080";
    static struct mg_mgr mgr;

    so5_log_info("INIT");
    mg_mgr_init(&mgr);

    so5_log_info("Listen");
    mg_listen(&mgr, addr, &client_handler, NULL);

    so5_log_info("POLL");
    while(true)
        mg_mgr_poll(&mgr, 100);

    return 0;
}
