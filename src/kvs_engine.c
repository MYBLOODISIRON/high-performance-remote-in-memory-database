#include <stdlib.h>
#include "kvs_engine.h"


kvs_engine_t *kvs_engine;

kvs_engine_t *select_kvs_engine(int engine){
	kvs_engine = NULL;
	switch(engine){
		#if ENABLE_ARRAY
		case KVS_ENGINE_ARRAY:
			kvs_engine = &kvs_engine_array;
			break;
		#endif

		#if ENABLE_RBTREE
		case KVS_ENGINE_RBTREE:
			kvs_engine = &kvs_engine_rbtree;
			break;
		#endif

		#if ENABLE_HASH
		case KVS_ENGINE_HASH:
			kvs_engine = &kvs_engine_hash;
			break;
		#endif

		default:
			printf("invalid engien.\n");
			exit(-1);
	}
	return kvs_engine;
}
