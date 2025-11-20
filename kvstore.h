
#ifndef __KV_STORE_H__
#define __KV_STORE_H__


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stddef.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "peer.h"
#include "memory_pool.h"

#define NETWORK_REACTOR 	0
#define NETWORK_PROACTOR	1
#define NETWORK_NTYCO		2
#define NETWORK_SELECT		NETWORK_REACTOR



#define KVS_MAX_TOKENS		128
#define KVS_MAX_STATEMENTS  128

#define ENABLE_ARRAY		1
#define ENABLE_RBTREE		1
#define ENABLE_HASH			1


#define LINE_MAX 2048
#define KVS_STATEMENT_SEPARATOR "@@"
#define KVS_RESPONSE_MSG_SEPARATOR "\r\n"


#define KVS_CONNECTION_STATUS_WAIT 0
#define KVS_CONNECTION_STATUS_PCKLEN_RECVD 1
#define KVS_CONNECTION_STATUS_REQUEST_PROCESSED 2
#define KVS_CONNECTION_STATUS_RESLEN_SEND 4
#define KVS_CONNECTION_STATUS_SEND_MSG_LENGTH_NEXT KVS_CONNECTION_STATUS_REQUEST_PROCESSED
#define KVS_CONNECTION_STATUS_SEND_MSG_NEXT KVS_CONNECTION_STATUS_RESLEN_SEND
#define KVS_CONNECTION_STATUS_RECV_MSG_LENGTH_NEXT KVS_CONNECTION_STATUS_WAIT
#define KVS_CONNECTION_STATUS_RECV_MSG_NEXT KVS_CONNECTION_STATUS_PCKLEN_RECVD

typedef struct kvs_connection_s{
	int fd;
	char *recv_buffer, *send_buffer;
	int recv_msg_length, send_msg_length, recv_buffer_length, send_buffer_length;
	int conn_status;
}kvs_connection_t;
#define KVS_MAX_CONNECTION 1048576
extern kvs_connection_t * connections[KVS_MAX_CONNECTION];

extern int kvs_connection_init(kvs_connection_t * connection);
extern int kvs_connection_destory(kvs_connection_t *connection);
extern kvs_connection_t* kvs_get_connection(int fd);
extern int kvs_connection_erase(int fd);
extern int kvs_connection_set_rbuffer(kvs_connection_t *conn, size_t buffer_length);
extern int kvs_connection_set_sbuffer(kvs_connection_t *conn, size_t buffer_length);
extern int kvs_process_request(kvs_connection_t *conn);
typedef int (*msg_handler)(kvs_connection_t *);


extern int reactor_start(unsigned short port, msg_handler handler);
extern int proactor_start(unsigned short port, msg_handler handler);
extern int ntyco_start(unsigned short port, msg_handler handler);


#define KVS_ENGINE_STATUS_RECOVERING_MASK 0b0000000000000001
typedef struct kvs_engine_s{
	unsigned short status;
	void (*init_engine) (void* );
	void (*destory_engine) (void);
	int (*set) (char* , char* );
	char* (*get) (char* );
	int (*mod) (char* , char* );
	int (*del) (char* );
	int (*exist) (char* );
	int (*save) (char*);
	int (*load_from_file) (char*);
	int (*log) (char*, char*, char*,char*);
	int (*recovery) (char*);
}kvs_engine_t;
extern kvs_engine_t *kvs_engine;
#if ENABLE_ARRAY

typedef struct kvs_array_item_s {
	char *key;
	char *value;
} kvs_array_item_t;

#define KVS_ARRAY_SIZE		1024

typedef struct kvs_array_s {
	kvs_array_item_t *table;
	int idx;
	int total;
} kvs_array_t;

extern kvs_engine_t kvs_engine_array;


#endif


#if ENABLE_RBTREE

#define RED				1
#define BLACK 			2

#define ENABLE_KEY_CHAR		1

#if ENABLE_KEY_CHAR
typedef char* KEY_TYPE;
#else
typedef int KEY_TYPE; // key
#endif

typedef struct _rbtree_node {
	unsigned char color;
	struct _rbtree_node *right;
	struct _rbtree_node *left;
	struct _rbtree_node *parent;
	KEY_TYPE key;
	void *value;
} rbtree_node;

typedef struct _rbtree {
	rbtree_node *root;
	rbtree_node *nil;
} rbtree;


typedef struct _rbtree kvs_rbtree_t;

int kvs_rbtree_create(kvs_rbtree_t *inst);
void kvs_rbtree_destory(kvs_rbtree_t *inst);
int kvs_rbtree_set(kvs_rbtree_t *inst, char *key, char *value);
char* kvs_rbtree_get(kvs_rbtree_t *inst, char *key);
int kvs_rbtree_del(kvs_rbtree_t *inst, char *key);
int kvs_rbtree_mod(kvs_rbtree_t *inst, char *key, char *value);
int kvs_rbtree_exist(kvs_rbtree_t *inst, char *key);

extern kvs_engine_t kvs_engine_rbtree;

#endif


#if ENABLE_HASH

#define MAX_KEY_LEN	128
#define MAX_VALUE_LEN	512
#define MAX_TABLE_SIZE	1024

#define ENABLE_KEY_POINTER	1


typedef struct hashnode_s {
#if ENABLE_KEY_POINTER
	char *key;
	char *value;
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


int kvs_hash_create(kvs_hash_t *hash);
void kvs_hash_destory(kvs_hash_t *hash);
int kvs_hash_set(hashtable_t *hash, char *key, char *value);
char * kvs_hash_get(kvs_hash_t *hash, char *key);
int kvs_hash_mod(kvs_hash_t *hash, char *key, char *value);
int kvs_hash_del(kvs_hash_t *hash, char *key);
int kvs_hash_exist(kvs_hash_t *hash, char *key);

extern kvs_engine_t kvs_engine_hash;

#endif


void *kvs_malloc(size_t size);
int kvs_free(void *ptr);

#endif

