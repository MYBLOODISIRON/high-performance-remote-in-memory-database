#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "kvs_resp_parser.h"
#include "memory_pool.h"
#include "kvs_list.h"
#include "kvs_ring_buffer.h"


int kvs_resp_stat_init(kvs_resp_stat_t *stat, unsigned int max_token_count){
    if(stat == NULL || max_token_count == 0) return -1;
    stat->token_count = 0;
    stat->expected_token_count = 0;

    kvs_resp_token_t *tokens = (kvs_resp_token_t*) kvs_malloc(max_token_count * sizeof(kvs_resp_token_t));
    if(tokens == NULL){
        stat->max_token_count = 0;
        stat->tokens = NULL;
        return -2;
    }
    memset(tokens, 0, max_token_count * sizeof(kvs_resp_token_t));

    stat->max_token_count = max_token_count;
    stat->tokens = tokens;
    return 0;
}

int kvs_resp_stat_destory(kvs_resp_stat_t *stat){
    if(stat == NULL) return -1;
    kvs_resp_token_t *token = NULL;
    for(int idx = 0; idx < stat->token_count; idx ++){
        token = stat->tokens + idx;
        if(token->token_data != NULL) kvs_free(token->token_data);

    }
    stat->token_count = 0;
    stat->expected_token_count = 0;
    stat->max_token_count = 0;
    if(stat->tokens != NULL) kvs_free(stat->tokens);
    stat->tokens = NULL;
    return 0;
}

int kvs_resp_stat_clear(kvs_resp_stat_t *stat){
    if(stat == NULL) return -1;
    kvs_resp_token_t *token = NULL;
    for(int idx = 0; idx < stat->token_count; idx ++){
        token = stat->tokens + idx;
        token->token_len = 0;
        kvs_free(token->token_data);
    }
    stat->token_count = 0;
    stat->expected_token_count = 0;
    return 0;
}

int kvs_resp_stat_extend_max_token(kvs_resp_stat_t *stat){
    if(stat->token_count < stat->max_token_count) return 1;
    unsigned int new_max = stat->max_token_count > 32 ? stat->max_token_count + 32 : stat->max_token_count * 2;
    kvs_resp_token_t *new_tokens = (kvs_resp_token_t*) kvs_malloc(new_max * sizeof(kvs_resp_token_t));
    if(new_tokens != NULL){
        memset(new_tokens, 0, new_max * sizeof(kvs_resp_token_t));
        stat->max_token_count = new_max;
        memcpy(new_tokens, stat->tokens, sizeof(kvs_resp_token_t) * stat->token_count);
        kvs_free(stat->tokens);
        stat->tokens = new_tokens;
        return 0;
    }
    return -1;
}


int kvs_resp_stat_append_token(kvs_resp_stat_t *stat, char *token, unsigned int token_len){
    if(stat == NULL || stat->tokens == NULL || token == NULL || token_len == 0) return -1;
    if(stat->token_count == stat->expected_token_count) return 1;
    if(stat->token_count >= stat->max_token_count){
        if(kvs_resp_stat_extend_max_token(stat) != 0) return -2;
    }

    kvs_resp_token_t *next_token = stat->tokens + stat->token_count;
    char *token_data = (char *) kvs_malloc(token_len + 1);
    if(token_data != NULL){
        memcpy(token_data, token, token_len);
        token_data[token_len] = '\0';
        next_token->token_data = token_data;
        next_token->token_len = token_len;
        stat->token_count ++;
        return 0;
    }
    return -3;
}


int kvs_resp_stat_set_expected_token_count(kvs_resp_stat_t *stat, unsigned int expected_token_count){
    if(stat == NULL) return -1;
    stat->expected_token_count = expected_token_count;
    return 0;
}




int kvs_resp_parser_init(kvs_resp_parser_t *parser){
    if(parser == NULL) return -1;
    parser->status = KVS_PARSER_STATUS_BEGIN;
    parser->expected_token_len = 0;
    if(0 == kvs_list_init(&parser->compelete_stat_list)){
        if(0 == kvs_resp_stat_init(&parser->incompelete_stat, 4)){
            if(0 == kvs_ring_buffer_init(&parser->token_buffer, 64)){
                return 0;
            }
            kvs_resp_stat_destory(&parser->incompelete_stat);
        }
        kvs_list_destory(&parser->compelete_stat_list);
    }
    return -2;
}


void free_stat_in_list_node(kvs_list_node_t *node){
    if(node == NULL) return ;
    kvs_resp_stat_t *stat = (kvs_resp_stat_t *)node->data;
    kvs_resp_stat_destory(stat);
    kvs_free(stat);
    node->data = NULL;
    return ;
}


int kvs_resp_parser_destory(kvs_resp_parser_t *parser){
    if(parser == NULL) return -1;
    parser->status = KVS_PARSER_STATUS_BEGIN;
    parser->expected_token_len = 0;
    kvs_list_traverse(&parser->compelete_stat_list, free_stat_in_list_node);
    kvs_list_destory(&parser->compelete_stat_list);
    kvs_ring_buffer_destory(&parser->token_buffer);
    kvs_resp_stat_destory(&parser->incompelete_stat);
    return 0;
}

int kvs_resp_clear_if_error_when_parser(kvs_resp_parser_t *parser){
    if(parser == NULL) return -1;
    parser->status = KVS_PARSER_STATUS_BEGIN;
    parser->expected_token_len = 0;
    kvs_resp_stat_clear(&parser->incompelete_stat);
    kvs_ring_buffer_clear(&parser->token_buffer);
    return 0;
}

static int cp_stat_to_list(kvs_resp_stat_t *stat, kvs_list_t *list){
    if(stat == NULL || list == NULL) return -1;
    kvs_resp_stat_t *cp_stat = (kvs_resp_stat_t *)kvs_malloc(sizeof(kvs_resp_stat_t));
    if(cp_stat != NULL){
        *cp_stat = *stat;
        kvs_list_node_t *node = kvs_list_create_node(cp_stat);
        if(node != NULL){
            kvs_list_insert(list, node);
            return 0;
        }
        kvs_free(cp_stat);
    }
    return -2;
}

int kvs_resp_parser(kvs_resp_parser_t *parser, char *msg, unsigned int msg_length){
    if(parser == NULL || msg == NULL || msg_length == 0) return -1;
    char byte = 0;
    for(int idx = 0; idx < msg_length; idx ++){
        byte = *(msg + idx);   
        switch(parser->status){
            case KVS_PARSER_STATUS_BEGIN:
                if(byte == '*') parser->status = KVS_PARSER_STATUS_READING_TOKEN_COUNT;
                else continue;
            break;
            case KVS_PARSER_STATUS_READING_TOKEN_COUNT:
                if((byte >= '0' && byte <= '9') || byte == '\r'){
                    kvs_ring_buffer_append(&parser->token_buffer, &byte, 1);
                }
                else if(byte == '\n' && kvs_ring_buffer_tail(&parser->token_buffer) == '\r'){
                    char str_token_count[64];
                    int buffer_data_len = kvs_ring_buffer_get_data_len(&parser->token_buffer);
                    if(buffer_data_len ==  kvs_ring_buffer_read(&parser->token_buffer, buffer_data_len, str_token_count)){
                        str_token_count[buffer_data_len] = '\0';
                        kvs_resp_stat_set_expected_token_count(&parser->incompelete_stat, atoi(str_token_count));
                        kvs_ring_buffer_forward(&parser->token_buffer, buffer_data_len);
                        parser->status = KVS_PARSER_STATUS_READING_TOKEN_LEN;
                    }
                    else{
                        kvs_resp_clear_if_error_when_parser(parser);
                    }

                }
                else{
                    kvs_resp_clear_if_error_when_parser(parser);
                }
            break;
            case KVS_PARSER_STATUS_READING_TOKEN_LEN:
                if(byte == '$'){

                }
                else if ((byte >= '0' && byte <= '9') || byte == '\r'){
                    kvs_ring_buffer_append(&parser->token_buffer, &byte, 1);
                }
                else if(byte == '\n' && '\r' == kvs_ring_buffer_tail(&parser->token_buffer)){
                    char str_token_len [64];
                    int buffer_data_len = kvs_ring_buffer_get_data_len(&parser->token_buffer);
                    if(buffer_data_len == kvs_ring_buffer_read(&parser->token_buffer, buffer_data_len, str_token_len)){
                        str_token_len[buffer_data_len] = '\0';
                        parser->expected_token_len = atoi(str_token_len);
                        kvs_ring_buffer_forward(&parser->token_buffer, buffer_data_len);
                        parser->status = KVS_PARSER_STATUS_READING_TOKEN;
                    }
                    else{
                        kvs_resp_clear_if_error_when_parser(parser);
                    }
                }
                else{
                    kvs_resp_clear_if_error_when_parser(parser);
                }
            break;
            case KVS_PARSER_STATUS_READING_TOKEN:
                if(byte == '\n' && '\r' == kvs_ring_buffer_tail(&parser->token_buffer)){
                    int token_ring_data_len = kvs_ring_buffer_get_data_len(&parser->token_buffer);
                    if(parser->expected_token_len == token_ring_data_len -1){
                        char token_buffer[1024];
                        char *token = token_buffer;
                        if(token_ring_data_len > 1024){
                            token = (char *) kvs_malloc(token_ring_data_len);
                            if(token == NULL){
                                kvs_resp_clear_if_error_when_parser(parser);
                                break;
                            }
                        }
                        if(token_ring_data_len == kvs_ring_buffer_read(&parser->token_buffer, token_ring_data_len, token)){
                            token[parser->expected_token_len] = '\0';
                            kvs_resp_stat_append_token(&parser->incompelete_stat, token, parser->expected_token_len);
                            kvs_ring_buffer_forward(&parser->token_buffer, token_ring_data_len);
                            parser->expected_token_len = 0;
                            if(parser->incompelete_stat.expected_token_count == parser->incompelete_stat.token_count){
                                parser->status = KVS_PARSER_STATUS_BEGIN;
                                cp_stat_to_list(&parser->incompelete_stat, &parser->compelete_stat_list);
                                kvs_resp_stat_t new_stat;
                                kvs_resp_stat_init(&new_stat, 4);
                                parser->incompelete_stat = new_stat;
                            }
                            else{
                                parser->status = KVS_PARSER_STATUS_READING_TOKEN_LEN;
                            }
                        }
                        else{
                            kvs_resp_clear_if_error_when_parser(parser);
                        }
                        if(token_ring_data_len > 1024){
                            kvs_free(token);
                        }

                    }
                    else{
                        kvs_ring_buffer_append(&parser->token_buffer, &byte, 1);
                    }
                }
                else{
                    kvs_ring_buffer_append(&parser->token_buffer, &byte, 1);
                }
            break;
        }
    }


    return 0;
}


int kvs_resp_parser_clear_compelete_stat(kvs_resp_parser_t *parser){
    if(parser == NULL) return -1;
    kvs_list_t * compelete_stat_list= &parser->compelete_stat_list;
    kvs_list_traverse(compelete_stat_list, free_stat_in_list_node);
    kvs_list_clear(compelete_stat_list);
    return 0;
}