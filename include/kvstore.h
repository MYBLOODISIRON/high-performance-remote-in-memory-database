#ifndef __KV_STORE_H__
#define __KV_STORE_H__

#include "kvs_connection.h"

#define KVS_MAX_TOKENS		128
#define KVS_MAX_STATEMENTS  128

#define KVS_STATEMENT_SEPARATOR     "@@"
#define KVS_RESPONSE_MSG_SEPARATOR  "\r\n"



typedef int (*msg_handler)(kvs_connection_t *);


extern int reactor_start(unsigned short port, msg_handler handler);
extern int proactor_start(unsigned short port, msg_handler handler);
extern int ntyco_start(unsigned short port, msg_handler handler);
extern int kvs_protocol(kvs_connection_t *conn);

#endif

