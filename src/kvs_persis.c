#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "kvs_persis.h"
#include "memory_pool.h"

int kvs_persis_save_kv(FILE* file, char *key, unsigned int key_length, char *value, unsigned int value_length){
    if(file == NULL || key == NULL || value == NULL || key_length == 0 || value_length == 0)return -1;
    fwrite(&key_length, 4, 1, file);
    fwrite(&value_length, 4, 1, file);
    fwrite(key, key_length, 1, file);
    fwrite(value, value_length, 1, file);
    return 0;
}

int kvs_persis_save(char *file_name, ENGINE_TRAVERSE save_data_to_file){
    if(file_name == NULL) return -1;
    FILE* file = fopen(file_name, "wb");
    if(file != NULL){
        save_data_to_file(file);
        fclose(file);
        return 0;
    }
    return -2;
}

int kvs_persis_load(char *file_name, ENGINE_SET_KV set_kv){
    if(file_name == NULL ) return -1;
    FILE *file = fopen(file_name, "rb");
    if(file != NULL){

        char key_buffer[256];
        char value_buffer[256];
        char *key = key_buffer;
        char *value = value_buffer;
        unsigned int key_length = 0;
        unsigned int value_length = 0;
        while(feof(file) == 0){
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
            set_kv(key, key_length, value, value_length);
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