#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#include "kvs_protocol.h"
#include "kvs_msg.h"
#include "kvs_engine.h"
#include "kvs_connection.h"
#include "memory_pool.h"
#include "kvs_log.h"
#include "kvs_persis.h"

const char* kvs_protocol_command[] = {
    "SET",  "GET",  "DEL",  "MOD",  "EXIST",
    "HSET", "HGET", "HDEL", "HMOD", "HEXIST",
    "RSET", "RGET", "RDEL", "RMOD", "REXIST",

    "SAVE"
};

enum kvs_protocol_cmd_len{
    KVS_PROT_CMDLEN_SET     = 3,
    KVS_PROT_CMDLEN_GET     = 3,
    KVS_PROT_CMDLEN_DEL     = 3,
    KVS_PROT_CMDLEN_MOD     = 3,
    KVS_PROT_CMDLEN_EXIST   = 5,

    KVS_PROT_CMDLEN_HSET    = 4,
    KVS_PROT_CMDLEN_HGET    = 4,
    KVS_PROT_CMDLEN_HDEL    = 4,
    KVS_PROT_CMDLEN_HMOD    = 4,
    KVS_PROT_CMDLEN_HEXIST  = 6,

    KVS_PROT_CMDLEN_RSET    = 4,
    KVS_PROT_CMDLEN_RGET    = 4,
    KVS_PROT_CMDLEN_RDEL    = 4,
    KVS_PROT_CMDLEN_RMOD    = 4,
    KVS_PROT_CMDLEN_REXIST  = 6,

    KVS_PROT_CMDLEN_SAVE    = 4,
};


const int kvs_protocol_cmd_len[] = {
    KVS_PROT_CMDLEN_SET,
    KVS_PROT_CMDLEN_GET,
    KVS_PROT_CMDLEN_DEL,
    KVS_PROT_CMDLEN_MOD,
    KVS_PROT_CMDLEN_EXIST,

    KVS_PROT_CMDLEN_HSET,
    KVS_PROT_CMDLEN_HGET,
    KVS_PROT_CMDLEN_HDEL,
    KVS_PROT_CMDLEN_HMOD,
    KVS_PROT_CMDLEN_HEXIST,

    KVS_PROT_CMDLEN_RSET,
    KVS_PROT_CMDLEN_RGET,
    KVS_PROT_CMDLEN_RDEL,
    KVS_PROT_CMDLEN_RMOD,
    KVS_PROT_CMDLEN_REXIST,

    KVS_PROT_CMDLEN_SAVE,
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


int kvs_protocol_search_cmd(char* command, unsigned int cmd_len){
    int cmd;
    for(cmd = KVS_PROT_CMD_START; cmd < KVS_PROT_CMD_COUNT; cmd ++){
        if(cmd_len == kvs_protocol_cmd_len[cmd] && 0 == strncmp(command, kvs_protocol_command[cmd], cmd_len)){
            break;
        }
    }

    return cmd;
}

int kvs_protocol_exec_stat(kvs_statement_t *stat, unsigned int *resp_len, const char **response){
    if(stat == NULL) return -1;
    if(resp_len != NULL) *resp_len = 0;
    if(response != NULL) *response = NULL;

    int cmd = kvs_protocol_search_cmd(stat->cmd, stat->cmd_length);

    int exec_status = 0;
    switch(cmd){
        #if ENABLE_ARRAY

        case KVS_PROT_CMD_SET:
            exec_status = kvs_engine_array.set(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
                kvs_log_record(stat);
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
            exec_status = kvs_engine_array.get(stat->key, stat->key_length, response, resp_len);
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
            exec_status = kvs_engine_array.del(stat->key, stat->key_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
                kvs_log_record(stat);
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
            exec_status = kvs_engine_array.mod(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
                kvs_log_record(stat);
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
            exec_status = kvs_engine_array.exist(stat->key, stat->key_length);
            if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else if(exec_status  == 0){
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
                kvs_log_record(stat);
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
            exec_status = kvs_engine_hash.get(stat->key, stat->key_length, response, resp_len);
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
            exec_status = kvs_engine_hash.del(stat->key, stat->key_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
                kvs_log_record(stat);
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
            exec_status = kvs_engine_hash.mod(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
                kvs_log_record(stat);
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
            exec_status = kvs_engine_hash.exist(stat->key, stat->key_length);
            if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else if(exec_status == 0){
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
                kvs_log_record(stat);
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
            exec_status = kvs_engine_rbtree.get(stat->key, stat->key_length, response, resp_len);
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
            exec_status = kvs_engine_rbtree.del(stat->key, stat->key_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
                kvs_log_record(stat);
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
            exec_status = kvs_engine_rbtree.mod(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = KVS_PROT_RESP_OK;
                kvs_log_record(stat);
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
            exec_status = kvs_engine_rbtree.exist(stat->key, stat->key_length);
            if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = KVS_PROT_RESP_EXIST;
            }
            else if(exec_status == 0){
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
            kvs_persis_save();
            *resp_len = KVS_PROT_RESPLEN_OK;
            *response = KVS_PROT_RESP_OK;
        break;

        default:
            return -2;
    }
    kvs_log_complete();
    return exec_status;
}



int kvs_protocol_exec_stat_for_log(kvs_statement_t *stat){
    if(stat == NULL) return -1;

    int cmd = kvs_protocol_search_cmd(stat->cmd, stat->cmd_length);

    int exec_status = 0;
    switch(cmd){
        #if ENABLE_ARRAY

        case KVS_PROT_CMD_SET:
            exec_status = kvs_engine_array.set(stat->key, stat->key_length, stat->value, stat->value_length);
        break;
        case KVS_PROT_CMD_DEL:
            exec_status = kvs_engine_array.del(stat->key, stat->key_length);
        break;
        case KVS_PROT_CMD_MOD:
            exec_status = kvs_engine_array.mod(stat->key, stat->key_length, stat->value, stat->value_length);
        break;

        #endif

        #if ENABLE_HASH

        case KVS_PROT_CMD_HSET:
            exec_status = kvs_engine_hash.set(stat->key, stat->key_length, stat->value, stat->value_length);
        break;
        case KVS_PROT_CMD_HDEL:
            exec_status = kvs_engine_hash.del(stat->key, stat->key_length);
        break;
        case KVS_PROT_CMD_HMOD:
            exec_status = kvs_engine_hash.mod(stat->key, stat->key_length, stat->value, stat->value_length);
        break;

        #endif

        #if ENABLE_RBTREE

        case KVS_PROT_CMD_RSET:
            exec_status = kvs_engine_rbtree.set(stat->key, stat->key_length, stat->value, stat->value_length);
        break;
        case KVS_PROT_CMD_RDEL:
            exec_status = kvs_engine_rbtree.del(stat->key, stat->key_length);
        break;
        case KVS_PROT_CMD_RMOD:
            exec_status = kvs_engine_rbtree.mod(stat->key, stat->key_length, stat->value, stat->value_length);
        break;

        #endif

        default:
            return -2;
    }

    return exec_status;
}

int kvs_protocol_is_resp_should_cpy(kvs_response_t *resp){
    // return: 0 is not; 1 is yes; <0 is error
    if(resp == NULL)
    return -1;
    const char *resp_content = resp->resp;
    if(resp_content != KVS_PROT_RESP_OK && resp_content != KVS_PROT_RESP_EXIST && resp_content != KVS_PROT_RESP_NOTEXIST && resp_content != KVS_PROT_RESP_ERROR){
        return 1;
    }
    else{
        return 0;
    }
}

int kvs_protocol_is_resp_should_free(kvs_response_t *resp){
    // return: 0 is not; 1 is yes; <0 is error
    if(resp == NULL)
    return -1;
    const char *resp_content = resp->resp;
    if(resp_content != KVS_PROT_RESP_OK && resp_content != KVS_PROT_RESP_EXIST && resp_content != KVS_PROT_RESP_NOTEXIST && resp_content != KVS_PROT_RESP_ERROR){
        return 1;
    }
    else{
        return 0;
    }
}

int kvs_protocol_process_request(kvs_connection_t *conn){
    if(conn == NULL) return -1;

    char *recv_msg = conn->recv_buffer;
    unsigned int n_statements = ntohl(*((unsigned int *)recv_msg));

    kvs_request_t msg;
    kvs_msg_request_init(&msg);
    kvs_msg_request_set_meta(&msg, conn->recv_msg_length, n_statements);
    kvs_msg_request_parser_statements(&msg, n_statements, recv_msg + 4);

    kvs_response_t *resp = kvs_msg_get_response(n_statements);

    for(int stat_index = 0; stat_index < n_statements; stat_index ++){
        kvs_protocol_exec_stat(&msg.statements[stat_index], &resp[stat_index].resp_len, &resp[stat_index].resp);

        if(kvs_protocol_is_resp_should_cpy(resp + stat_index) == 1){
            char *resp_cpy = (char*) kvs_malloc(resp[stat_index].resp_len + 1);
            memcpy(resp_cpy, resp[stat_index].resp, resp[stat_index].resp_len);
            resp[stat_index].resp = resp_cpy;
        }

    }
    kvs_msg_request_destory(&msg);

    kvs_responses_t resps;
    kvs_msg_responses_init(&resps);
    kvs_msg_response_attach_resps(&resps, resp, n_statements);

    kvs_connection_set_sbuffer(conn, resps.msg_total_length + 1);
    kvs_msg_responses_construct(&resps, conn->send_buffer, conn->send_buffer_length);
    conn->send_msg_length = resps.msg_total_length;
    conn->send_buffer[resps.msg_total_length] = '\0';

    for(int resp_index = 0; resp_index < resps.n_resps; resp_index ++){
        if(kvs_protocol_is_resp_should_free(resp + resp_index) == 1){
            kvs_free((void*)resp[resp_index].resp);
        }
    }

    kvs_msg_responses_destory(&resps);
    return 0;
}