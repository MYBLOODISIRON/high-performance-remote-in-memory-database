#ifndef __KVS_PERSIS_H__
#define __KVS_PERSIS_H__

#include "kvs_engine.h"

int kvs_persis_save_pair    (FILE *file, char *key, unsigned int key_length, char *value, unsigned int value_length, enum kvs_engine engine);
int kvs_persis_save         (void);
int kvs_persis_load         (void);
#endif