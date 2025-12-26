#ifndef __KVS_ENGINE_H__
#define __KVS_ENGINE_H__

#define ENABLE_ARRAY		1
#define ENABLE_RBTREE		1
#define ENABLE_HASH			1

#define KVS_ENGINE_ARRAY 	0
#define KVS_ENGINE_RBTREE 	1
#define KVS_ENGINE_HASH 	2

#define KVS_ENGINE_STATUS_RECOVERING_MASK 0b0000000000000001

typedef struct kvs_engine_s{
	unsigned short status;
	void		(*init_engine)		(void);
	void		(*destory_engine)	(void);
	int			(*set)				(char*, unsigned int, char*, unsigned int);
	int 		(*get)				(char*, unsigned int, const char**, unsigned int*);
	int			(*mod)				(char*, unsigned int, char*, unsigned int);
	int			(*del)				(char*, unsigned int);
	int			(*exist)			(char*, unsigned int);
	int (*save) (char*);
	int (*load_from_file) (char*);
	int (*log) (char*, char*, char*,char*);
	int (*recovery) (char*);
}kvs_engine_t;

extern kvs_engine_t *kvs_engine;

extern kvs_engine_t* select_kvs_engine(int engine);
extern int kvs_engine_init(void);
extern int kvs_engine_destory(void);
extern int kvs_engine_load_from_file(void);
extern int kvs_engine_save_data(void);
extern int kvs_engine_recovery(void);

#include "kvs_engine_array.h"
#include "kvs_engine_hash.h"
#include "kvs_engine_rbtree.h"
#endif