#ifndef __KVS_ENGINE_RBTREE_H__
#define __KVS_ENGINE_RBTREE_H__

#include "kvs_engine.h"

#if ENABLE_RBTREE

#define KVS_ENGINE_RBTREE_DATA_FILE_NAME	"engine-rbtree.data"
#define KVS_ENGINE_RBTREE_LOG_PATH 	"engine-rbtree.log"

#define RED				1
#define BLACK 			2

#define ENABLE_KEY_CHAR		1

#if ENABLE_KEY_CHAR
typedef char* KEY_TYPE;
#else
typedef int KEY_TYPE; // key
#endif

extern kvs_engine_t kvs_engine_rbtree;

typedef struct _rbtree_node {
	unsigned char color;
	struct _rbtree_node *right;
	struct _rbtree_node *left;
	struct _rbtree_node *parent;
	KEY_TYPE key;
	char*value;

	unsigned int key_length, value_length;
} rbtree_node;

typedef struct _rbtree {
	rbtree_node *root;
	rbtree_node *nil;
	unsigned int pair_count;
} rbtree;


typedef struct _rbtree kvs_rbtree_t;



#endif

#endif