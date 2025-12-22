#ifndef __KVS_ENGINE_HASH_H__
#define __KVS_ENGINE_HASH_H__

#include "kvs_engine.h"
#if ENABLE_HASH

#define KVS_ENGINE_HASH_DATA_PATH 	"engine-hash.data"
#define KVS_ENGINE_HASH_LOG_PATH	"engine-hash.log"


#define MAX_KEY_LEN	128
#define MAX_VALUE_LEN	512
#define MAX_TABLE_SIZE	1024

#define ENABLE_KEY_POINTER	1


extern kvs_engine_t kvs_engine_hash;

typedef struct hashnode_s {
#if ENABLE_KEY_POINTER
	char *key;
	char *value;
	unsigned int key_length, value_length;
#else
	char key[MAX_KEY_LEN];
	char value[MAX_VALUE_LEN];
#endif
	struct hashnode_s *next;
	
} hashnode_t;


typedef struct hashtable_s {

	hashnode_t **nodes; //* change **, 

	int max_slots;
	int count;

} hashtable_t;

typedef struct hashtable_s kvs_hash_t;



#endif

#endif