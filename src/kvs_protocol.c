#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#include "kvs_protocol.h"
#include "kvs_msg.h"
#include "kvs_engine.h"
#include "kvs_connection.h"
#include "memory_pool.h"

const char* kvs_protocol_command[] = {
    "SET",  "GET",  "DEL",  "MOD",  "EXIST",
    "HSET", "HGET", "HDEL", "HMOD", "HEXIST",
    "RSET", "RGET", "RDEL", "RMOD", "REXIST",

    "SAVE"
};


enum kvs_protocol_command{
    KVS_PROT_CMD_START = 0,
    
    KVS_PROT_CMD_SET = KVS_PROT_CMD_START,
    KVS_PROT_CMD_GET,
    KVS_PROT_CMD_DEL,
    KVS_PROT_CMD_MOD,
    KVS_PROT_CMD_EXIST,

    KVS_PROT_CMD_HSET,
    KVS_PROT_CMD_HGET,
    KVS_PROT_CMD_HDEL,
    KVS_PROT_CMD_HMOD,
    KVS_PROT_CMD_HEXIST,

    KVS_PROT_CMD_RSET,
    KVS_PROT_CMD_RGET,
    KVS_PROT_CMD_RDEL,
    KVS_PROT_CMD_RMOD,
    KVS_PROT_CMD_REXIST,

    KVS_PROT_CMD_SAVE,

    KVS_PROT_CMD_COUNT
};


const char* kvs_protocol_resp[] = {
    "OK",   "ERROR",    "EXIST",
    "NOT EXIST"
};

#define KVS_PROT_RESP_OK        kvs_protocol_resp[0]
#define KVS_PROT_RESP_ERROR     kvs_protocol_resp[1]
#define KVS_PROT_RESP_EXIST     kvs_protocol_resp[2]
#define KVS_PROT_RESP_NOTEXIST  kvs_protocol_resp[3]


enum kvs_protocol_resp_len{
    KVS_PROT_RESPLEN_OK         = 2,
    KVS_PROT_RESPLEN_ERROR      = 5,
    KVS_PROT_RESPLEN_EXIST      = 5,
    KVS_PROT_RESPLEN_NOTEXIST   = 9
};


int kvs_protocol_search_cmd(char* command){
    int cmd;
    for(cmd = KVS_PROT_CMD_START; cmd < KVS_PROT_CMD_COUNT; cmd ++){
        if(0 == strcmp(command, kvs_protocol_command[cmd])){
            break;
        }
    }

    return cmd;
}

int kvs_protocol_exec_stat(kvs_statement_t *stat, unsigned int *resp_len, const char **response){
    if(stat == NULL) return -1;
    if(resp_len != NULL) *resp_len = 0;
    if(response != NULL) *response = NULL;

    int cmd = kvs_protocol_search_cmd(stat->cmd);

    int exec_status = 0;
    switch(cmd){
        #if ENABLE_ARRAY

        case KVS_PROT_CMD_SET:
            exec_status = kvs_engine_array.set(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_GET:
            exec_status = kvs_engine_array.get(stat->key, response, resp_len);
            if(exec_status == 0){

            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_DEL:
            exec_status = kvs_engine_array.del(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_MOD:
            exec_status = kvs_engine_array.mod(stat->key, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_EXIST:
            exec_status = kvs_engine_array.exist(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else if(exec_status >0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;

        #endif

        #if ENABLE_HASH

        case KVS_PROT_CMD_HSET:
            exec_status = kvs_engine_hash.set(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_HGET:
            exec_status = kvs_engine_hash.get(stat->key, response, resp_len);
            if(exec_status == 0){

            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_HDEL:
            exec_status = kvs_engine_hash.del(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_HMOD:
            exec_status = kvs_engine_hash.mod(stat->key, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_HEXIST:
            exec_status = kvs_engine_hash.exist(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else if(exec_status >0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;

        #endif

        #if ENABLE_RBTREE

        case KVS_PROT_CMD_RSET:
            exec_status = kvs_engine_rbtree.set(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_RGET:
            exec_status = kvs_engine_rbtree.get(stat->key, response, resp_len);
            if(exec_status == 0){

            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_RDEL:
            exec_status = kvs_engine_rbtree.del(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_RMOD:
            exec_status = kvs_engine_rbtree.mod(stat->key, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;
        case KVS_PROT_CMD_REXIST:
            exec_status = kvs_engine_rbtree.exist(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else if(exec_status >0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = KVS_PROT_RESP_NOTEXIST;
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = KVS_PROT_RESP_ERROR;
            }
        break;

        #endif


        case KVS_PROT_CMD_SAVE:
        break;

        default:
            return -2;
    }

    return exec_status;
}



int kvs_protocol_exec_stat_for_log(kvs_statement_t *stat){
    if(stat == NULL) return -1;

    int cmd = kvs_protocol_search_cmd(stat->cmd);

    int exec_status = 0;
    switch(cmd){
        #if ENABLE_ARRAY

        case KVS_PROT_CMD_SET:
            exec_status = kvs_engine_array.set(stat->key, stat->key_length, stat->value, stat->value_length);
        break;
        case KVS_PROT_CMD_DEL:
            exec_status = kvs_engine_array.del(stat->key);
        break;
        case KVS_PROT_CMD_MOD:
            exec_status = kvs_engine_array.mod(stat->key, stat->value, stat->value_length);
        break;

        #endif

        #if ENABLE_HASH

        case KVS_PROT_CMD_HSET:
            exec_status = kvs_engine_hash.set(stat->key, stat->key_length, stat->value, stat->value_length);
        break;
        case KVS_PROT_CMD_HDEL:
            exec_status = kvs_engine_hash.del(stat->key);
        break;
        case KVS_PROT_CMD_HMOD:
            exec_status = kvs_engine_hash.mod(stat->key, stat->value, stat->value_length);
        break;

        #endif

        #if ENABLE_RBTREE

        case KVS_PROT_CMD_RSET:
            exec_status = kvs_engine_rbtree.set(stat->key, stat->key_length, stat->value, stat->value_length);
        break;
        case KVS_PROT_CMD_RDEL:
            exec_status = kvs_engine_rbtree.del(stat->key);
        break;
        case KVS_PROT_CMD_RMOD:
            exec_status = kvs_engine_rbtree.mod(stat->key, stat->value, stat->value_length);
        break;

        #endif

        default:
            return -2;
    }

    return exec_status;
}

int kvs_protocol_resp_const
(unsigned int resp_len[],const char* partial_resp[], unsigned int resp_count, kvs_connection_t* conn){
    if(conn == NULL || resp_len == NULL || partial_resp == NULL || resp_count == 0)return -1;

    unsigned int total_len = 0;
    int resp_idx = 0;
    for(resp_idx = 0; resp_idx < resp_count; resp_idx ++){
        total_len += resp_len[resp_idx];
    }
    total_len += (sizeof(KVS_PROT_RESPS_SAPARATOR) * resp_count);

    kvs_connection_set_sbuffer(conn, total_len + 1);
    conn->send_msg_length = total_len;

    char *write_position = conn->send_buffer;
    for(resp_idx = 0; resp_idx < resp_count; resp_idx ++){
        write_position += sprintf(write_position, "%s"KVS_PROT_RESPS_SAPARATOR, partial_resp[resp_idx]);
    }

    return 0;
}

int kvs_protocol_process_request(kvs_connection_t *conn){
    if(conn == NULL) return -1;

    char *recv_msg = conn->recv_buffer;
    unsigned int n_statements = ntohl(*((unsigned int *)recv_msg));

    kvs_msg_t msg;
    kvs_msg_init(&msg);
    kvs_msg_set_meta(&msg, conn->recv_msg_length, n_statements);
    kvs_msg_attach_statements(&msg, n_statements, recv_msg + 4);

    const char* *responses = (const char**)kvs_malloc(n_statements * sizeof(void*));
    unsigned int *resp_len = (unsigned int*)kvs_malloc(n_statements * sizeof(void*));

    for(int stat_index = 0; stat_index < n_statements; stat_index ++){
        kvs_protocol_exec_stat(&msg.statements[stat_index], &resp_len[stat_index], &responses[stat_index]);
    }

    kvs_protocol_resp_const(resp_len, responses, n_statements, conn);

    kvs_free(responses);
    kvs_free(resp_len);
    kvs_msg_destory(&msg);
    return 0;
}