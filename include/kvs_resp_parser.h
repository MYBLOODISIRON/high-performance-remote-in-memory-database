#ifndef __KVS_RESP_PARSER_H__
#define __KVS_RESP_PARSER_H__

#include "kvs_ring_buffer.h"
#include "kvs_list.h"

typedef struct kvs_resp_token_s{
    unsigned int    token_len;
    char            *token_data;    
}kvs_resp_token_t;


typedef struct kvs_resp_stat_s{
    unsigned int        token_count;
    unsigned int        expected_token_count;
    unsigned int        max_token_count;
    kvs_resp_token_t    *tokens;
}kvs_resp_stat_t;


enum kvs_parser_status{
    KVS_PARSER_STATUS_BEGIN ,
    KVS_PARSER_STATUS_READING_TOKEN_COUNT,
    KVS_PARSER_STATUS_READING_TOKEN,
    KVS_PARSER_STATUS_READING_TOKEN_LEN
};

typedef struct kvs_resp_parser_s{
    enum kvs_parser_status  status;
    unsigned int            expected_token_len;
    kvs_list_t              compelete_stat_list;
    kvs_resp_stat_t         incompelete_stat;
    kvs_ring_buffer_t       token_buffer;
}kvs_resp_parser_t;


int kvs_resp_parser_init        (kvs_resp_parser_t *parser);
int kvs_resp_parser_destory     (kvs_resp_parser_t *parser);
int kvs_resp_parser             (kvs_resp_parser_t *parser, char *msg, unsigned int msg_length);
int kvs_resp_parser_clear_compelete_stat    (kvs_resp_parser_t *parser);

#endif