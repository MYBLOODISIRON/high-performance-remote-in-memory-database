#ifndef __KVS_LOG_H__
#define __KVS_LOG_H__
#include "kvs_msg.h"

int kvs_log_recovery        ();
int kvs_log_record          (kvs_statement_t *stat);
int kvs_log_complete        ();

#endif