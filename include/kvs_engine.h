#ifndef __KVS_ENGINE_H__
#define __KVS_ENGINE_H__

#define ENABLE_ARRAY		1
#define ENABLE_RBTREE		1
#define ENABLE_HASH			1

enum kvs_engine{
	KVS_ENGINE_START = 0,
	KVS_ENGINE_ARRAY = KVS_ENGINE_START,
	KVS_ENGINE_HASH,
	KVS_ENGINE_RBTREE,
	KVS_ENGINE_COUNT
};


#define KVS_ENGINE_LOG_FILE_NAME "kvs.log"
#define KVS_ENGINE_DATA_FILE_NAME "kvs.data"

typedef struct kvs_engine_s{
	void		(*init_engine)		(void);
	void		(*destory_engine)	(void);
	int			(*set)				(char*, unsigned int, char*, unsigned int);
	int 		(*get)				(char*, unsigned int, const char**, unsigned int*);
	int			(*mod)				(char*, unsigned int, char*, unsigned int);
	int			(*del)				(char*, unsigned int);
	int			(*exist)			(char*, unsigned int);
}kvs_engine_t;


extern kvs_engine_t* select_kvs_engine(int engine);
extern int kvs_engine_init(void);
extern int kvs_engine_destory(void);

#include "kvs_engine_array.h"
#include "kvs_engine_hash.h"
#include "kvs_engine_rbtree.h"
#endif