#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kvs_protocol.h"
#include "kvs_msg.h"
#include "kvs_engine.h"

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

int kvs_protocol_exec_stat(kvs_statement_t *stat, unsigned int *resp_len, char **response){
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
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = "EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_GET:
            exec_status = kvs_engine_array.get(stat->key, response, resp_len);
            if(exec_status == 0){

            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_DEL:
            exec_status = kvs_engine_array.del(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_MOD:
            exec_status = kvs_engine_array.mod(stat->key, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_EXIST:
            exec_status = kvs_engine_array.exist(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = "EXIST";
            }
            else if(exec_status >0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;

        #endif

        #if ENABLE_HASH

        case KVS_PROT_CMD_HSET:
            exec_status = kvs_engine_hash.set(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = "EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_HGET:
            exec_status = kvs_engine_hash.get(stat->key, response, resp_len);
            if(exec_status == 0){

            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_HDEL:
            exec_status = kvs_engine_hash.del(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_HMOD:
            exec_status = kvs_engine_hash.mod(stat->key, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_HEXIST:
            exec_status = kvs_engine_hash.exist(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = "EXIST";
            }
            else if(exec_status >0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;

        #endif

        #if ENABLE_RBTREE

        case KVS_PROT_CMD_RSET:
            exec_status = kvs_engine_rbtree.set(stat->key, stat->key_length, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = "EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_RGET:
            exec_status = kvs_engine_rbtree.get(stat->key, response, resp_len);
            if(exec_status == 0){

            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_RDEL:
            exec_status = kvs_engine_rbtree.del(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_RMOD:
            exec_status = kvs_engine_rbtree.mod(stat->key, stat->value, stat->value_length);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_OK;
                *response = "OK";
            }
            else if(exec_status > 0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
            }
        break;
        case KVS_PROT_CMD_REXIST:
            exec_status = kvs_engine_rbtree.exist(stat->key);
            if(exec_status == 0){
                *resp_len = KVS_PROT_RESPLEN_EXIST;
                *response = "EXIST";
            }
            else if(exec_status >0){
                *resp_len = KVS_PROT_RESPLEN_NOTEXIST;
                *response = "NOT EXIST";
            }
            else{
                *resp_len = KVS_PROT_RESPLEN_ERROR;
                *response = "ERROR";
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