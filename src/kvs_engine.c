#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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



int kvs_engine_init(void){
	#if ENABLE_ARRAY
		kvs_engine_array.init_engine(NULL);
	#endif
	#if ENABLE_HASH
		kvs_engine_hash.init_engine(NULL);
	#endif
	#if ENABLE_RBTREE
		kvs_engine_rbtree.init_engine(NULL);
	#endif
	return 0;
}

int kvs_engine_destory(void){
	#if ENABLE_ARRAY
		kvs_engine_array.destory_engine();
	#endif
	#if ENABLE_HASH
		kvs_engine_hash.destory_engine();
	#endif
	#if ENABLE_RBTREE
		kvs_engine_rbtree.destory_engine();
	#endif
	return 0;
}

int kvs_engine_load(void){
	#if ENABLE_ARRAY
		kvs_engine_array.load_from_file("data/engine_array.data");
	#endif
	
	return 0;
}