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

int kvs_engine_load_from_file(void){
	#if ENABLE_ARRAY
		kvs_engine_array.load_from_file(KVS_ENGINE_ARRAY_DATA_PATH);
	#endif
	#if ENABLE_HASH
		kvs_engine_hash.load_from_file(KVS_ENGINE_HASH_DATA_PATH);
	#endif
	#if ENABLE_RBTREE
		kvs_engine_rbtree.load_from_file(KVS_ENGINE_RBTREE_DATA_PATH);
	#endif
	return 0;
}

extern int clean_log(char*path);
int kvs_engine_save_data(void){
	#if ENABLE_ARRAY
		kvs_engine_array.save(KVS_ENGINE_ARRAY_DATA_PATH);
		clean_log(KVS_ENGINE_ARRAY_LOG_PATH);
	#endif 
	#if ENABLE_HASH
		kvs_engine_hash.save(KVS_ENGINE_HASH_DATA_PATH);
		clean_log(KVS_ENGINE_ARRAY_LOG_PATH);
	#endif
	#if ENABLE_RBTREE
		kvs_engine_rbtree.save(KVS_ENGINE_RBTREE_DATA_PATH);
		clean_log(KVS_ENGINE_ARRAY_LOG_PATH);
	#endif
	return 0;
}


int kvs_engine_recovery(){
	#if ENABLE_ARRAY
		select_kvs_engine(KVS_ENGINE_ARRAY);
		kvs_engine_array.recovery(KVS_ENGINE_ARRAY_LOG_PATH);
	#endif
	#if ENABLE_HASH
		select_kvs_engine(KVS_ENGINE_HASH);
		kvs_engine_hash.recovery(KVS_ENGINE_HASH_LOG_PATH);
	#endif
	#if ENABLE_RBTREE
		select_kvs_engine(KVS_ENGINE_RBTREE);
		kvs_engine_rbtree.recovery(KVS_ENGINE_RBTREE_LOG_PATH);
	#endif
	return 0;
}