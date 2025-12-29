#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include "kvs_config.h"

kvs_config_t global_config;

const char *kvs_config_key[]={
    "HOST PORT",
    "DATA PATH",
    "ENABLE LOG",
    "LOG PATH",
    "ENABLE PEER",
    "IS MASTER",
    "MASTER IP",
    "MASTER PORT",
};

enum kvs_config_key{
    KVS_CONFIG_KEY_START = 0,

    KVS_CONFIG_KEY_HOST_PORT = KVS_CONFIG_KEY_START,
    KVS_CONFIG_KEY_DATA_PATH,
    KVS_CONFIG_KEY_ENABLE_LOG,
    KVS_CONFIG_KEY_LOG_PATH,
    KVS_CONFIG_KEY_ENABLE_PEER,
    KVS_CONFIG_KEY_IS_MASTER,
    KVS_CONFIG_KEY_MASTER_IP,
    KVS_CONFIG_KEY_MASTER_PORT,

    KVS_CONFIG_KEY_COUNT,
};

int kvs_config_doing(enum kvs_config_key key, char *value){
    if(value == NULL)return -1;
    extern kvs_config_t global_config;
    switch(key){
        case KVS_CONFIG_KEY_HOST_PORT:
            global_config.host_port = atoi(value);
        break;
        case KVS_CONFIG_KEY_ENABLE_LOG:
            if(0 == strcmp(value, "ON")){
                global_config.enable_log = 1;
            }
            else if(0 == strcmp(value, "OFF")){
                global_config.enable_log = 0;
            }
            else{
                return -2;
            }
        break;
        case KVS_CONFIG_KEY_ENABLE_PEER:
            if(0 == strcmp(value, "ON")){
                global_config.enable_peer = 1;
            }
            else if(0 == strcmp(value, "OFF")){
                global_config.enable_peer = 0;
            }
            else{
                return -2;
            }
        break;
        case KVS_CONFIG_KEY_IS_MASTER:
            if(0 == strcmp(value, "YES")){
                global_config.is_master = 1;
            }
            else if(0 == strcmp(value, "NO")){
                global_config.is_master = 0;
            }
            else{
                return -2;
            }
        break;
        case KVS_CONFIG_KEY_MASTER_IP:
            strcpy(global_config.master_ip, value);    
        break;
        case KVS_CONFIG_KEY_MASTER_PORT:
            global_config.master_port = atoi(value);
        break;
        case KVS_CONFIG_KEY_DATA_PATH:
            strcpy(global_config.data_path, value);
        break;
        case KVS_CONFIG_KEY_LOG_PATH:
            strcpy(global_config.log_path, value);
        break;
        default:
            return -3;
        break;
    }
    return 0;
}


char* kvs_config_skip_blank(char* entry){
    if(entry == NULL)
    return NULL;
    char *cur = entry;
    while(*cur != '\0'){
        if(*cur == ' ' || *cur == '\n' || *cur == '\t'){
            cur += 1;
        }
        else{
            return cur;
        }
    }
    return NULL;
}

int kvs_configure(char* key, char *value){
    if(key == NULL || value == NULL) return -1;
    int key_int;
    for(key_int = KVS_CONFIG_KEY_START; key_int < KVS_CONFIG_KEY_COUNT; key_int ++){
        if(0 == strcmp(key, kvs_config_key[key_int]))break;
    }
    return kvs_config_doing(key_int, value);
}

char* kvs_config_filed_trim(char * filed, unsigned int length){
    if(filed == NULL || length == 0) return NULL;
    unsigned int cur = length;
    while(filed[cur] == '\0' || filed[cur] == '\n' || filed[cur] == ' ' || filed[cur] == '\t'){
        if(cur == 0){
            return NULL;
        }
        cur--;
    }
    filed[cur + 1] = '\0';
    return filed;
}

int kvs_config_line_parser(char *line){
    if(line == NULL){
        return -1;
    }
    char *str = kvs_config_skip_blank(line);
    char *cur = str;
    unsigned int filed_length = 0;
    while(*cur != '=' && *cur != '\0'){
        filed_length ++;
        cur += 1;
    }
    if(filed_length == 0)return -2;
    *cur = '\0';
    char*key = kvs_config_filed_trim(str, filed_length);
    str = kvs_config_skip_blank(cur+1);
    filed_length = strlen(str);
    char *value = kvs_config_filed_trim(str, filed_length);
    return kvs_configure(key, value);
}

int kvs_config_load_config(char *path){
    if(path == NULL){
        return -1;
    }
    FILE* config = fopen(path, "r");
    if(config != NULL){
        strcpy(global_config.config_file_path, path);
        int config_fd = fileno(config);
        struct stat config_stat;
        fstat(config_fd, &config_stat);
        global_config.mtime = config_stat.st_mtime;
        char line_buffer[128];
        fgets(line_buffer, 128, config);
        while(feof(config) == 0){
            if(*line_buffer == '\n'){
                fgets(line_buffer, 128, config);
                continue;
            }
            kvs_config_line_parser(line_buffer);
            fgets(line_buffer, 128, config);
        }
        fclose(config);
    }
    return -2;
}

int kvs_config_reload_config(){
    struct stat config_stat;
    stat(global_config.config_file_path, &config_stat);
    if(global_config.mtime < config_stat.st_mtime){
        kvs_config_load_config(global_config.config_file_path);
    }
    return 0;
}


// int main(int argc, char *argv[]){
//     kvs_config_load_config(argv[1]);
//     printf("%d %d %d %s %d\n", global_config.host_port, global_config.enable_peer, global_config.is_master, global_config.master_ip, global_config.master_port);
// }