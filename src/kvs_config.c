#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kvs_config.h"

const char *kvs_config_key={
    "HOST PORT",
};

enum kvs_config_key{
    KVS_CONFIG_KEY_START = 0,
    KVS_CONFIG_HOST_PORT = KVS_CONFIG_KEY_START,
    KVS_CONFIG_KEY_COUNT,
};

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

int kvs_config_set(char* key, char *value){
    if(key == NULL || value == NULL) return -1;
    int key_int;
    for(key_int = KVS_CONFIG_KEY_START; key_int < KVS_CONFIG_KEY_COUNT; key_int ++){
        if(0 == strcmp(key, kvs_config_key[key_int]))break;
    }

    switch(key_int){
        
    }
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
    return kvs_config_set(key, value);
}

int kvs_config_load_config(char *path){
    if(path == NULL){
        return -1;
    }
    FILE* config = fopen(path, 'r');
    if(config != NULL){
        char line_buffer[128];
        fgets(line_buffer, 128, config);
        while(feof(config) == 0){
            kvs_config_line_parser(line_buffer);
            fgets(line_buffer, 128, config);
        }
        close(config);
    }
    return -2;
}