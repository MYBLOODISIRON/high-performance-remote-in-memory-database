#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <stdarg.h>

#include "kvs_protocol.h"
#include "kvs_msg.h"
#include "kvs_engine.h"
#include "kvs_connection.h"
#include "memory_pool.h"
#include "kvs_log.h"
#include "kvs_persis.h"
#include "kvs_resp_parser.h"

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
            *resp_len = KVS_PROT_RESPLEN_OK;
            *response = KVS_PROT_RESP_OK;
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

int kvs_protocol_process_request_normal(kvs_connection_t *conn){
    if(conn == NULL) return -1;

    while(1){
    unsigned int recv_msg_body_len = 0;
    kvs_ring_buffer_read(&conn->recv_ring, 4, (char *)&recv_msg_body_len);
    recv_msg_body_len = ntohl(recv_msg_body_len);
    int ring_data_len = kvs_ring_buffer_get_data_len(&conn->recv_ring);
    if(ring_data_len < recv_msg_body_len + 4){
        return 1;
    }
    char msg_buffer [1024];
    char *recv_msg = msg_buffer;
    if(1024 < recv_msg_body_len + 4){
        recv_msg = (char *)kvs_malloc(recv_msg_body_len + 4);
        if(recv_msg == NULL) return -1;
    }

    kvs_ring_buffer_read(&conn->recv_ring, recv_msg_body_len + 4, recv_msg);
    kvs_ring_buffer_forward(&conn->recv_ring, recv_msg_body_len + 4);
    unsigned int n_statements = ntohl(*((unsigned int*)(recv_msg + 4)));
    kvs_request_t msg;
    kvs_msg_request_init(&msg);
    kvs_msg_request_set_meta(&msg, recv_msg_body_len, n_statements);
    kvs_msg_request_parser_statements(&msg, n_statements, recv_msg + 8);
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

    if(1024 < recv_msg_body_len + 4){
        kvs_free(recv_msg);
    }

    kvs_responses_t resps;
    kvs_msg_responses_init(&resps);
    kvs_msg_response_attach_resps(&resps, resp, n_statements);
    char send_buffer [1024];
    char *send_msg = send_buffer;
    unsigned int send_buffer_len = 1024;
    if(1024 < resps.msg_total_length){
        send_msg = (char *) kvs_malloc(resps.msg_total_length);
        send_buffer_len = resps.msg_total_length;
    }

    kvs_msg_responses_construct(&resps, send_msg, send_buffer_len);
    kvs_ring_buffer_append(&conn->send_ring, send_msg, resps.msg_total_length);

    if(1024 < resps.msg_total_length){
        kvs_free(send_msg);
    }


    for(int resp_index = 0; resp_index < resps.n_resps; resp_index ++){
        if(kvs_protocol_is_resp_should_free(resp + resp_index) == 1){
            kvs_free((void*)resp[resp_index].resp);
        }
    }

    kvs_msg_responses_destory(&resps);
    }
    
    return 0;
}

static kvs_statement_t resp_to_normal(kvs_resp_stat_t *resp_stat){
    kvs_statement_t statement;
    memset(&statement, 0, sizeof(kvs_statement_t));
    statement.n_fileds = resp_stat->token_count;
    kvs_resp_token_t *token;
    for(int idx = 0; idx < resp_stat->token_count; idx ++){
        token = &resp_stat->tokens[idx];
        switch(idx){
            case 0:{
                statement.cmd_length = token->token_len;
                statement.cmd = token->token_data;
                break;
            }
            case 1:{
                statement.key_length = token->token_len;
                statement.key = token->token_data;
                break;
            }
            case 2:{
                statement.value_length = token->token_len;
                statement.value = token->token_data;
                break;
            }
        }
    }

    return statement;
}

static void execute_stat_resp_list_node_handler(kvs_list_node_t *node, va_list args){
    kvs_resp_stat_t *stat = (kvs_resp_stat_t*) node->data;
    kvs_ring_buffer_t *send_ring = va_arg(args, kvs_ring_buffer_t *);

    unsigned int    resp_len = 0;
    char *          p_resp = NULL;
    kvs_statement_t statement = resp_to_normal(stat);
    kvs_protocol_exec_stat(&statement, &resp_len, (const char **)&p_resp);

    if(p_resp == KVS_PROT_RESP_OK || p_resp == KVS_PROT_RESP_NOTEXIST || p_resp == KVS_PROT_RESP_EXIST){
        kvs_ring_buffer_append(send_ring, "+", 1);
        kvs_ring_buffer_append(send_ring, p_resp, resp_len);
        kvs_ring_buffer_append(send_ring, "\r\n", 2);
    }
    else if(p_resp == KVS_PROT_RESP_ERROR){
        kvs_ring_buffer_append(send_ring, "-", 1);
        kvs_ring_buffer_append(send_ring, p_resp, resp_len);
        kvs_ring_buffer_append(send_ring, "\r\n", 2);
    }
    else{
        kvs_ring_buffer_append(send_ring, "$", 1);
        char str_of_token_len [64];
        int  len_of_str = sprintf(str_of_token_len, "%d", resp_len);
        kvs_ring_buffer_append(send_ring, str_of_token_len, len_of_str);
        kvs_ring_buffer_append(send_ring, "\r\n", 2);
        kvs_ring_buffer_append(send_ring, p_resp, resp_len);
        kvs_ring_buffer_append(send_ring, "\r\n", 2);
    }

    return ;
}

int kvs_protocol_process_request_resp(kvs_connection_t *conn){
    if(conn == NULL) return -1;
    char msg [1024];
    int read_data_len = 0;
    while((read_data_len = kvs_connection_read_data(conn, 1024, msg, KVS_CONN_BUFFER_TYPE_RECV_RING)) > 0){
        kvs_resp_parser(&conn->resp_parser, msg, read_data_len);
        kvs_connection_ring_forward(conn, read_data_len, KVS_CONN_BUFFER_TYPE_RECV_RING);
    }
    kvs_list_traverse_with_arg(&conn->resp_parser.compelete_stat_list, execute_stat_resp_list_node_handler, &conn->send_ring);
    kvs_resp_parser_clear_compelete_stat(&conn->resp_parser);
    return 0;
}

int kvs_protocol_process_request(kvs_connection_t *conn){
    if(conn == NULL) return -1;
    switch (conn->protocol){
        case KVS_CONN_PROT_NON:{
            char conn_first_char;
            kvs_connection_read_data(conn, 1, &conn_first_char, KVS_CONN_BUFFER_TYPE_RECV_RING);
            if(conn_first_char == '*'){
                conn->protocol = KVS_CONN_PROT_RESP;
                return kvs_protocol_process_request_resp(conn);
            }
            else{
                conn->protocol = KVS_CONN_PROT_NORMAL;
                return kvs_protocol_process_request_normal(conn);
            }
        }
        case KVS_CONN_PROT_RESP:{
            return kvs_protocol_process_request_resp(conn);
        }
        case KVS_CONN_PROT_NORMAL:{
            return kvs_protocol_process_request_normal(conn);
        }
        default:{
            return -1;
        }
    }
}