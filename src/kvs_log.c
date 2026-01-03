#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <liburing.h>
#include <unistd.h>
#include "kvs_log.h"
#include "kvs_protocol.h"
#include "kvs_msg.h"
#include "kvs_config.h"
#include "kvs_engine.h"
#include "memory_pool.h"
#define KVS_LOG_RING_ENTRIES 1024

typedef struct kvs_log_submit_info_s{
    char *log_buffer;
    unsigned int log_length;
    int log_fd;
}kvs_log_submit_info_t;


struct io_uring ring;
struct io_uring *log_ring = NULL;
int log_fd = 0;
char last_log_path[256];

extern int kvs_protocol_exec_stat_for_log(kvs_statement_t *stat);

int _kvs_log_recovery(char *path){
    if(path == NULL)return -1;
    if(global_config.enable_log == 0) return 1;
    FILE *log = fopen(path, "rb");
    if(log != NULL){

        char key_buffer[256];
        char value_buffer[256];
        char cmd_buffer[256];
        char *cmd = cmd_buffer;
        char *key = key_buffer;
        char *value = value_buffer;
        unsigned char n_fileds;
        unsigned int key_length, value_length, cmd_length;
        kvs_statement_t stat;
        while(feof(log) == 0){
            fread(&n_fileds, 1, 1, log);
            stat.n_fileds = n_fileds;
            fread(&cmd_length, 4, 1, log);
            stat.cmd_length = cmd_length;
            if(cmd_length > 256){
                cmd = (char*)kvs_malloc(cmd_length);
            }
            else{
                cmd = cmd_buffer;
            }
            fread(cmd, cmd_length, 1, log);
            stat.cmd = cmd;
            if(n_fileds > 1){
                fread(&key_length, 4, 1, log);
                stat.key_length = key_length;
                if(key_length > 256){
                    key = (char*)kvs_malloc(key_length);
                }
                else{
                    key = key_buffer;
                }
                fread(key, key_length, 1, log);
                stat.key = key;
            }
            if(n_fileds > 2){
                fread(&value_length, 4, 1, log);
                stat.value_length = value_length;
                if(value_length > 256){
                    value = (char*)kvs_malloc(value_length);
                }
                else{
                    value = value_buffer;
                }
                fread(value, value_length, 1, log);
                stat.value = value;
            }
            kvs_protocol_exec_stat_for_log(&stat);
            if(n_fileds > 1 && key_length > 256){
                kvs_free(key);
            }
            if(n_fileds > 2 && value_length > 256){
                kvs_free(value);
            }
        }

        fclose(log);
        return 0;
    }
    return -2;
}


int kvs_log_construct(kvs_statement_t *stat, char *log_data){
    if(stat == NULL || log_data == NULL) return -1;
    char *position = log_data;
    memcpy(position, &stat->n_fileds, 1);
    position += 1;
    memcpy(position, &stat->cmd_length, 4);
    position += 4;
    memcpy(position, stat->cmd, stat->cmd_length);
    position += stat->cmd_length;
    if(stat->n_fileds > 1){
        memcpy(position, &stat->key_length, 4);
        position += 4;
        memcpy(position, stat->key, stat->key_length);
        position += stat->key_length;
    }
    if(stat->n_fileds > 2){
        memcpy(position, &stat->value_length, 4);
        position += 4;
        memcpy(position, stat->value, stat->value_length);
    }
    return 0;
}

int kvs_log_init(char *log_path){
    if(log_path == NULL) return -1;
    if(log_ring == NULL){
        struct io_uring_params params;
        memset(&params, 0, sizeof(params));
        io_uring_queue_init_params(KVS_LOG_RING_ENTRIES, &ring, &params);
        log_ring = &ring;
    }
    if(log_fd <= 0){
        log_fd = open(log_path, O_WRONLY | O_CREAT | O_APPEND, 0644);
        strcpy(last_log_path, log_path);
    }
    else{
        if(strcmp(last_log_path, log_path) != 0){
            close(log_fd);
            log_fd = open(log_path, O_WRONLY | O_CREAT | O_APPEND, 0644);
            strcpy(last_log_path, log_path);
        }
    }
    return 0;
}

int _kvs_log_record(char *path, kvs_statement_t *stat){
    if(path == NULL || stat == NULL) return -1;
    if(global_config.enable_log == 1){
        kvs_log_init(path);
        unsigned int log_length = 5 + stat->cmd_length;
        if(stat->n_fileds > 1){
            log_length += (4 + stat->key_length);
        }
        if(stat->n_fileds > 2){
            log_length += (4 + stat->value_length);
        }
        char *log = (char *)kvs_malloc(log_length);

        kvs_log_construct(stat, log);
        kvs_log_submit_info_t *info = (kvs_log_submit_info_t*)kvs_malloc(sizeof(kvs_log_submit_info_t));
        info->log_buffer = log;
        info->log_length = log_length;
        info->log_fd = log_fd;

        struct io_uring_sqe *sqe = io_uring_get_sqe(log_ring);
        io_uring_sqe_set_data(sqe, info);
        io_uring_prep_write(sqe, log_fd, log, log_length, -1);
        io_uring_submit(log_ring);
        return 0;
    }
    else{
        if(log_ring != NULL){
            io_uring_queue_exit(log_ring);
            log_ring = NULL;
        }
        if(log_fd > 0){
            close(log_fd);
            log_fd = 0;
        }
    }
    return 1;
}


int kvs_log_complete(){
    if(log_ring == NULL) return -1;
    if(global_config.enable_log == 1){
        struct io_uring_cqe *cqe[128];
        int n_complete = io_uring_peek_batch_cqe(log_ring, cqe, 128);
        for(int i = 0; i < n_complete; i++){
            struct io_uring_cqe *cur_cqe = cqe[i];
            kvs_log_submit_info_t *info = io_uring_cqe_get_data(cur_cqe);
            kvs_free(info->log_buffer);
            kvs_free(info);
        }
        io_uring_cq_advance(log_ring, n_complete);
        return 0;
    }
    return 1;
}

int kvs_log_recovery(){
    if(global_config.log_path[0] != '\0'){
        char log_path[256];
        sprintf(log_path, "%s%s", global_config.log_path, KVS_ENGINE_LOG_FILE_NAME);
        return _kvs_log_recovery(log_path);
    }
    else{
        return _kvs_log_recovery(KVS_ENGINE_LOG_FILE_NAME);
    }
}

int kvs_log_record(kvs_statement_t *stat){
    if(global_config.log_path[0] != '\0'){
        if(global_config.enable_log == 1)mkdir(global_config.log_path, 0755);
        char log_path [256];
        sprintf(log_path, "%s%s", global_config.log_path, KVS_ENGINE_LOG_FILE_NAME);
        return _kvs_log_record(log_path, stat);
    }
    else{
        return _kvs_log_record(KVS_ENGINE_LOG_FILE_NAME, stat);
    }
}