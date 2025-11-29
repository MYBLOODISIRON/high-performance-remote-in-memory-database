#ifndef __KVS_ENGINE_ARRAY_H__
#define __KVS_ENGINE_ARRAY_H__

#include "kvs_engine.h"
#if ENABLE_ARRAY


#define KVS_ENGINE_ARRAY_DATA_PATH 	"data/engine-array.data"
#define KVS_ENGINE_ARRAY_LOG_PATH 	"log/engine-array.log"
#define KVS_ARRAY_SIZE		1024

extern kvs_engine_t kvs_engine_array;

typedef struct kvs_array_item_s {
	char *key;
	char *value;
} kvs_array_item_t;


typedef struct kvs_array_s {
	kvs_array_item_t *table;
	int idx;
	int total;
} kvs_array_t;

#endif

#endif