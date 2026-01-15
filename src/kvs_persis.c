#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "kvs_persis.h"
#include "memory_pool.h"
#include "kvs_engine.h"
#include "kvs_config.h"

int kvs_persis_mark_engine(FILE *file, enum kvs_engine engine){
    if(file == NULL || engine >= KVS_ENGINE_COUNT || engine < 0) return -1;
    unsigned char engine_mark = (unsigned char)engine;
    fwrite(&engine_mark, 1, 1, file);
    return 0;
}

int kvs_persis_save_kv(FILE* file, char *key, unsigned int key_length, char *value, unsigned int value_length){
    if(file == NULL || key == NULL || value == NULL || key_length == 0 || value_length == 0)return -1;
    fwrite(&key_length, 4, 1, file);
    fwrite(&value_length, 4, 1, file);
    fwrite(key, key_length, 1, file);
    fwrite(value, value_length, 1, file);
    return 0;
}

int kvs_persis_save_pair(FILE *file, char *key, unsigned int key_length, char *value, unsigned int value_length, enum kvs_engine engine){
    int ret = kvs_persis_mark_engine(file, engine);
    if(ret != 0)return ret;
    ret = kvs_persis_save_kv(file, key, key_length, value, value_length);
    if(ret != 0)return ret;
    return 0;
}

extern int array_traverse_save  (FILE *file);
extern int hash_traverse_save   (FILE *file);
extern int rbtree_traverse_save (FILE *file);
int _kvs_persis_save(char *file_name){
    if(file_name == NULL) return -1;
    FILE *file = fopen(file_name, "wb");
    if(file != NULL){
        for(int i = KVS_ENGINE_START; i < KVS_ENGINE_COUNT; i ++){
            switch(i){
                case KVS_ENGINE_ARRAY:
                    array_traverse_save(file);
                break;
                case KVS_ENGINE_HASH:
                    hash_traverse_save(file);
                break;
                case KVS_ENGINE_RBTREE:
                    rbtree_traverse_save(file);
                break;
            }
        }
        fclose(file);
        return 0;
    }
    return -2;
}

int kvs_persis_save(){
    if(global_config.data_path[0] != '\0'){
        char file_name [256];
        mkdir(global_config.data_path, 0755);
        sprintf(file_name, "%s%s", global_config.data_path, KVS_ENGINE_DATA_FILE_NAME);
        _kvs_persis_save(file_name);
        return 0;
    }
    else{
        _kvs_persis_save(KVS_ENGINE_DATA_FILE_NAME);
        return 0;
    }
}

extern int array_load_kv(char *key, unsigned int key_length, char *value, unsigned int value_length);
extern int hash_load_kv(char *key, unsigned int key_length, char *value, unsigned int value_length);
extern int rbtree_load_kv(char *key, unsigned int key_length, char *value, unsigned int value_length);
int kvs_persis_load_to_engine(enum kvs_engine engine, char *key, unsigned int key_length, char *value, unsigned int value_length){
    if(engine < 0 || engine >= KVS_ENGINE_COUNT) return -1;
    if(key == NULL || key_length == 0 || value == NULL || value_length == 0)return -2;
    switch(engine){
        case KVS_ENGINE_ARRAY:
            array_load_kv(key, key_length, value, value_length);
        break;
        case KVS_ENGINE_HASH:
            hash_load_kv(key, key_length, value, value_length);
        break;
        case KVS_ENGINE_RBTREE:
            rbtree_load_kv(key, key_length, value, value_length);
        break;
        default:
            return -3;
    }
    return 0;
}

int _kvs_persis_load(char *file_name){
    if(file_name == NULL ) return -1;
    FILE *file = fopen(file_name, "rb");
    if(file != NULL){

        enum kvs_engine engine;
        char key_buffer[256];
        char value_buffer[256];
        char *key = key_buffer;
        char *value = value_buffer;
        unsigned int key_length = 0;
        unsigned int value_length = 0;
        while(feof(file) == 0){
            fread(&engine, 1, 1, file);
            fread(&key_length, 4, 1, file);
            fread(&value_length, 4, 1, file);
            if(key_length > 256){
                key = (char *)kvs_malloc(key_length);
            }
            else{
                key = key_buffer;
            }
            if(value_length > 256){
                value = (char*) kvs_malloc(value_length);
            }
            else{
                value = value_buffer;
            }
            fread(key, key_length, 1, file);
            fread(value, value_length, 1, file);

            kvs_persis_load_to_engine(engine, key, key_length, value, value_length);

            if(key_length > 256){
                kvs_free(key);
            }
            if(value_length > 256){
                kvs_free(value);
            }
        }
        fclose(file);
        return 0;
    }
    return -2;
}


int kvs_persis_load(){
    if(global_config.data_path[0] != '\0'){
        char file_name[256];
        sprintf(file_name, "%s%s", global_config.data_path, KVS_ENGINE_DATA_FILE_NAME);
        _kvs_persis_load(file_name);
        return 0;
    }
    else{
        _kvs_persis_load(KVS_ENGINE_DATA_FILE_NAME);
        return 0;
    }
}