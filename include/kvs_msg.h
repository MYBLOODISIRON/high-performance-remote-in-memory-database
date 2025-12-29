#ifndef __KVS_MSG_H__
#define __KVS_MSG_H__

typedef struct kvs_statement_s{
    unsigned char   n_fileds;
    unsigned int    cmd_length;
    char            *cmd;
    unsigned int    key_length;
    char            *key;
    unsigned int    value_length;
    char            *value;
}kvs_statement_t;

typedef struct kvs_request_s{
    unsigned int        msg_total_length;
    unsigned int        msg_body_length;
    unsigned int        n_statements;
    kvs_statement_t     *statements;
}kvs_request_t;

int kvs_msg_request_init                (kvs_request_t *msg);
int kvs_msg_request_destory             (kvs_request_t *msg);
int kvs_msg_request_parser_statements   (kvs_request_t *msg, unsigned int n_statements, char *statements);
int kvs_msg_request_set_meta            (kvs_request_t *msg, unsigned int msg_body_length, unsigned int n_statements);
kvs_statement_t* kvs_msg_get_statements (unsigned int count);
int kvs_msg_request_construct           (kvs_request_t* request, char* request_buffer, unsigned int buffer_length);
int kvs_msg_request_attach_statements   (kvs_request_t *request, kvs_statement_t* statements, unsigned int n_statements);


typedef struct kvs_repsonse_s{
    unsigned int    resp_len;
    const char      *resp;
}kvs_response_t;

typedef struct kvs_responses_s{
    unsigned int    msg_total_length;
    unsigned int    msg_body_length;
    unsigned int    n_resps;
    kvs_response_t  *resps;
}kvs_responses_t;

int kvs_msg_responses_init              (kvs_responses_t* resps);
int kvs_msg_responses_destory           (kvs_responses_t *resps);
int kvs_msg_response_attach_resps       (kvs_responses_t* responses, kvs_response_t* resp, unsigned int n_resps);
int kvs_msg_responses_construct         (kvs_responses_t* responses, char *responses_buffer, unsigned int buffer_length);
kvs_response_t* kvs_msg_get_response    (unsigned int count);
int kvs_msg_response_set_meta           (kvs_responses_t *resps, unsigned int msg_body_length, unsigned int n_resps);
int kvs_msg_responses_parser_resps      (kvs_responses_t *resps, unsigned int n_resps, char *msg);


#endif