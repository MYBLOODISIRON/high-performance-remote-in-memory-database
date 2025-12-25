#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include "memory_pool.h"
#include "kvs_msg.h"


int kvs_msg_stat_reset(kvs_statement_t* statement);
unsigned int kvs_msg_stat_assignment(kvs_statement_t* statement, char *stat_start){
    // return the statement length when success; otherwise return 0;
    // 必须使用kvs_msg_stat_reset重置statement
    if(statement == NULL || stat_start == NULL) return 0;
    char *position = stat_start;
    unsigned int stat_length = 0;
    
    statement->n_fileds = *((unsigned char*)position);
    position += 1;

    statement->cmd_length = ntohl(*((unsigned int*)position));
    position += 4;

    char *cmdcp = (char*)kvs_malloc(statement->cmd_length + 1);
    if(cmdcp == NULL){
        kvs_msg_stat_reset(statement);
        return 0;
    }
    strncpy(cmdcp, position, statement->cmd_length);
    statement->cmd = cmdcp;
    position += statement->cmd_length;

    stat_length += (5 + statement->cmd_length);

    if(statement->n_fileds > 1){
        statement->key_length = ntohl(*((unsigned int*)position));
        position += 4;

        char* keycp = (char*)kvs_malloc(statement->key_length + 1);
        if(keycp == NULL){
            kvs_msg_stat_reset(statement);
            return 0;
        }
        strncpy(keycp, position, statement->key_length);
        statement->key = keycp;
        position += statement->key_length;

        stat_length += (4 + statement->key_length);
    }
    else{
        statement->key_length = 0;
        statement->key = NULL;
    }

    if(statement->n_fileds > 2){
        statement->value_length = ntohl(*((unsigned int*)position));
        position += 4;

        char *valuecp = (char*)kvs_malloc(statement->value_length + 1);
        if(valuecp == NULL){
            kvs_msg_stat_reset(statement);
            return 0;
        }
        strncpy(valuecp, position, statement->value_length);
        statement->value = valuecp;

        stat_length += (4 + statement->value_length);
    }
    else{
        statement->value_length = 0;
        statement->value = NULL;
    }

    return stat_length;
}


int kvs_msg_stat_reset(kvs_statement_t* statement){
    // @retutn: <0 error; =0 success
    if(statement == NULL) return -1;

    if(statement->cmd != NULL)kvs_free(statement->cmd);
    if(statement->key != NULL)kvs_free(statement->key);
    if(statement->value != NULL)kvs_free(statement->value);

    statement->cmd = NULL;
    statement->key = NULL;
    statement->value = NULL;
    statement->n_fileds = 0;
    statement->cmd_length = 0;
    statement->key_length = 0;
    statement->value_length = 0;
    return 0;
}



int kvs_msg_request_init(kvs_request_t *msg){
    if(msg == NULL) return -1;
    msg->msg_total_length = 0;
    msg->n_statements = 0;
    msg->statements = NULL;

    return 0;
}

int kvs_msg_request_destroy(kvs_request_t *msg){
    if(msg == NULL) return -1;
    if(msg->statements == NULL){
        msg->msg_total_length = msg->n_statements = 0;
        return 0;
    }
    int stat_index = 0;
    for(stat_index = 0; stat_index < msg->n_statements; stat_index ++){
        kvs_statement_t *stat = msg->statements + stat_index;
        kvs_msg_stat_reset(stat);
    }
    kvs_free(msg->statements);
    msg->msg_total_length = msg->n_statements = 0;
    return 0;
}

int kvs_msg_request_parser_statements(kvs_request_t *msg, unsigned int n_statements, char *statements_buffer){

    if(msg == NULL || statements_buffer == NULL) return -1;

    char *position = statements_buffer;
    msg->n_statements = n_statements;

    kvs_statement_t *statements = (kvs_statement_t*)kvs_malloc(msg->n_statements * sizeof(kvs_statement_t));
    if(statements != NULL){
        msg->statements = statements;
        for(int index = 0; index < msg->n_statements; index ++){
            unsigned int stat_len = kvs_msg_stat_assignment(msg->statements + index, position);
            if(stat_len != 0){
                position += stat_len;
            }
            else{
                msg->n_statements = index;
                return -3;
            }
        }
        return 0;
    }
    msg->n_statements = 0;
    return -2;
}

int kvs_msg_request_set_meta(kvs_request_t *msg, unsigned int msg_total_length, unsigned int n_statements){
    if(msg == NULL) return -1;
    if(msg->statements == NULL){
        msg->msg_total_length = msg_total_length;
        msg->n_statements = n_statements;
        return 0;
    }
    
    return 1;
}

int kvs_msg_responses_init(kvs_responses_t *resps){
    if(resps == NULL) return -1;
    resps->msg_total_length = 0;
    resps->n_resps = 0;
    resps->resps = NULL;
    return 0;
}

int kvs_msg_responses_destory(kvs_responses_t *resps){
    if(resps == NULL) return -1;
    if(resps->resps != NULL){
        kvs_free(resps->resps);
        resps->msg_total_length = 0;
        resps->n_resps = 0;
        return 0;
    }
    else{
        resps->msg_total_length = 0;
        resps->n_resps = 0;
        return 0;
    }
}

int kvs_msg_calculate_resp_len(kvs_response_t *resp, unsigned int n_resps, unsigned int *msg_total_len){
    if(resp == NULL || n_resps == 0 || msg_total_len == NULL) return -1;
    unsigned int len = 8 + 4 * n_resps;

    for(int i = 0; i < n_resps; i ++){
        len += resp[i].resp_len;
    }

    *msg_total_len = len;
    return 0;
}

int kvs_msg_response_attach_resps(kvs_responses_t* responses, kvs_response_t* resp, unsigned int n_resps){
    if(responses == NULL || resp == NULL || n_resps == 0) return -1;
    responses->n_resps = n_resps;
    responses->resps = resp;
    kvs_msg_calculate_resp_len(resp, n_resps, (unsigned int*)responses);
    return 0;
}

int kvs_msg_responses_construct(kvs_responses_t *responses, char *responses_buffer, unsigned int buffer_length){
    if(responses == NULL || responses_buffer == NULL || responses->resps == NULL)return -1;
    if(responses -> msg_total_length > buffer_length)return -2;

    char *position = responses_buffer;
    int data = htonl(responses->msg_total_length);
    memcpy(position, &data, 4);
    position += 4;

    data = htonl(responses->n_resps);
    memcpy(position, &data, 4);
    position += 4;

    int resp_idx = 0;
    kvs_response_t* resp = NULL;
    for(resp_idx = 0; resp_idx < responses->n_resps; resp_idx ++){
        resp = responses->resps + resp_idx;
        data = htonl(resp->resp_len);
        memcpy(position, &data, 4);
        position +=4;

        memcpy(position, resp->resp, resp->resp_len);
        position += resp->resp_len;
    }
    return 0;
}

kvs_response_t* kvs_msg_get_response(unsigned int count){
    return (kvs_response_t*)kvs_malloc(count * sizeof(kvs_responses_t));
}