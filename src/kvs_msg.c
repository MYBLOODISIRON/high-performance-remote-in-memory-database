#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include "memory_pool.h"
#include "kvs_msg.h"


int kvs_statement_init(kvs_statement_t *stat){
    if(stat == NULL) return -1;
    stat->n_fileds = 0;
    stat->cmd_length = 0;
    stat->cmd = NULL;
    stat->key_length = 0;
    stat->key = NULL;
    stat->value_length = 0;
    stat->value = NULL;
    return 0;
}

int kvs_statement_destory(kvs_statement_t* stat){
    if(stat == NULL) return -1;
    stat->n_fileds = 0;
    stat->cmd_length = 0;
    stat->cmd = NULL;
    stat->key_length = 0;
    stat->key = NULL;
    stat->value_length = 0;
    stat->value = NULL;
    return 0;
}


int kvs_statement_parser(kvs_statement_t *stat, char *msg, unsigned int msg_len){
    // return value: <0 error; >=0 parsered length of a statement;
    if(stat == NULL || msg == NULL || msg_len < 0) return -1;
    char *position = msg;

    if(position[0] != '*') return 0;
}



unsigned int kvs_msg_stat_assignment(kvs_statement_t* statement, char *stat_start, unsigned int msg_len){
    // return the statement length when success; otherwise return 0;
    if(statement == NULL || stat_start == NULL || msg_len == 0) return 0;
    char *position = stat_start;
    unsigned int stat_length = 0;
    
    statement->n_fileds = *((unsigned char*)position);
    position += 1;

    statement->cmd_length = ntohl(*((unsigned int*)position));
    position += 4;

    statement->cmd = position;
    position += statement->cmd_length;

    stat_length += (5 + statement->cmd_length);

    if(statement->n_fileds > 1){
        statement->key_length = ntohl(*((unsigned int*)position));
        position += 4;

        statement->key = position;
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

        statement->value = position;

        stat_length += (4 + statement->value_length);
    }
    else{
        statement->value_length = 0;
        statement->value = NULL;
    }

    return stat_length;
}



int kvs_msg_request_init(kvs_request_t *msg){
    if(msg == NULL) return -1;
    msg->msg_total_length = 0;
    msg->msg_body_length = 0;
    msg->n_statements = 0;
    msg->statements = NULL;

    return 0;
}

int kvs_msg_request_destory(kvs_request_t *msg){
    if(msg == NULL) return -1;
    if(msg->statements == NULL){
        msg->msg_body_length = msg->msg_total_length = msg->n_statements = 0;
        return 0;
    }
    kvs_free(msg->statements);
    msg->statements = NULL;
    msg->msg_body_length = msg->msg_total_length = msg->n_statements = 0;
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

int kvs_msg_request_set_meta(kvs_request_t *msg, unsigned int msg_body_length, unsigned int n_statements){
    if(msg == NULL) return -1;
    if(msg->statements == NULL){
        msg->msg_body_length = msg_body_length;
        msg->msg_total_length = msg_body_length + 4;
        msg->n_statements = n_statements;
        return 0;
    }
    
    return 1;
}


kvs_statement_t* kvs_msg_get_statements(unsigned int count){
    return (kvs_statement_t*)kvs_malloc(count * sizeof(kvs_statement_t));
}


int kvs_msg_request_construct(kvs_request_t* request, char* request_buffer, unsigned int buffer_length){
    if(request == NULL || request_buffer == NULL || request->statements == NULL) return -1;
    if(request->msg_total_length > buffer_length)return -2;

    char* position = request_buffer;
    int data = htonl(request->msg_body_length);
    memcpy(position, &data, 4);
    position += 4;

    data = htonl(request->n_statements);
    memcpy(position, &data, 4);
    position += 4;

    int stat_idx = 0;
    kvs_statement_t* stat;
    for(stat_idx = 0; stat_idx < request->n_statements; stat_idx ++){
        stat = request->statements + stat_idx;

        memcpy(position, &stat->n_fileds, 1);
        position += 1;

        data = htonl(stat->cmd_length);
        memcpy(position, &data, 4);
        position += 4;

        memcpy(position, stat->cmd, stat->cmd_length);
        position += stat->cmd_length;

        if(stat->n_fileds > 1){
            data = htonl(stat->key_length);
            memcpy(position, &data, 4);
            position += 4;

            memcpy(position, stat->key, stat->key_length);
            position += stat->key_length;
        }
        if(stat->n_fileds > 2){
            data = htonl(stat->value_length);
            memcpy(position, &data, 4);
            position += 4;

            memcpy(position, stat->value, stat->value_length);
            position += stat->value_length;
        }
    }
    return 0;
}


int kvs_msg_calculate_req_len(kvs_statement_t* statements, unsigned int n_statements, unsigned int *msg_total_length){
    if(statements == NULL || n_statements == 0 || msg_total_length == 0)return -1;
    unsigned int len = 8 + 5 * n_statements;
    for(int i = 0; i < n_statements; i ++){
        len += statements[i].cmd_length;
        if(statements[i].n_fileds > 1){
            len += (4 + statements[i].key_length);
        }
        if(statements[i].n_fileds > 2){
            len += (4 + statements[i].value_length);
        }
    }
    *msg_total_length = len;
    return 0;
}


int kvs_msg_request_attach_statements(kvs_request_t *request, kvs_statement_t* statements, unsigned int n_statements){
    if(request == NULL || statements == NULL || n_statements == 0)return -1;
    request->n_statements = n_statements;
    request->statements = statements;
    kvs_msg_calculate_req_len(statements, n_statements, (unsigned int*)request);
    request->msg_body_length = request->msg_total_length - 4;
    return 0;
}


int kvs_msg_responses_init(kvs_responses_t *resps){
    if(resps == NULL) return -1;
    resps->msg_total_length = 0;
    resps->msg_body_length = 0;
    resps->n_resps = 0;
    resps->resps = NULL;
    return 0;
}

int kvs_msg_responses_destory(kvs_responses_t *resps){
    if(resps == NULL) return -1;
    if(resps->resps != NULL){
        kvs_free(resps->resps);
        resps->msg_total_length = 0;
        resps->msg_body_length = 0;
        resps->n_resps = 0;
        return 0;
    }
    else{
        resps->msg_total_length = 0;
        resps->msg_body_length = 0;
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
    kvs_msg_calculate_resp_len(resp, n_resps, &responses->msg_total_length);
    responses->msg_body_length = responses->msg_total_length - 4;
    return 0;
}

int kvs_msg_responses_construct(kvs_responses_t *responses, char *responses_buffer, unsigned int buffer_length){
    if(responses == NULL || responses_buffer == NULL || responses->resps == NULL)return -1;
    if(responses -> msg_total_length > buffer_length)return -2;

    char *position = responses_buffer;
    int data = htonl(responses->msg_body_length);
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
    return (kvs_response_t*)kvs_malloc(count * sizeof(kvs_response_t));
}


int kvs_msg_response_set_meta(kvs_responses_t *resps, unsigned int msg_body_length, unsigned int n_resps){
    if(resps == NULL)return 0;

    if(resps->resps == NULL){
        resps->msg_body_length = msg_body_length;
        resps->msg_total_length = msg_body_length + 4;
        resps->n_resps = n_resps;
        return 0;
    }

    return 1;
}


int kvs_msg_responses_parser_resps(kvs_responses_t* resps, unsigned int n_resps, char *msg){
    if(resps == NULL || msg == NULL || n_resps == 0)return -1;
    char *position = msg;
    resps->n_resps = n_resps;
    kvs_response_t *response = (kvs_response_t*)kvs_malloc(n_resps * sizeof(kvs_response_t));
    if(response != NULL){
        resps->resps = response;
        for(int i = 0; i < n_resps; i++){
            response[i].resp_len = ntohl(*((unsigned int*)position));
            position += 4;
            response[i].resp = position;
            position += response[i].resp_len;
        }
        return 0;
    }
    resps->n_resps = 0;
    return -2;
}