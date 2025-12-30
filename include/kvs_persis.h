#ifndef __KVS_PERSIS_H__
#define __KVS_PERSIS_H__

typedef int (* ENGINE_TRAVERSE) (FILE*);
typedef int (* ENGINE_SET_KV)   (char*, unsigned int, char*, unsigned int);

int kvs_persis_save_kv  (FILE *file, char *key, unsigned int key_length, char *value, unsigned int value_length);
int kvs_persis_save (char *file_name, ENGINE_TRAVERSE save_data_to_file);
int kvs_persis_load (char *file_name, ENGINE_SET_KV set_kv);

#endif