#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>


#include "kvs_engine_array.h"
#include "memory_pool.h"
#include "kvs_persis.h"
#include "kvs_config.h"
#include "kvs_engine.h"
// singleton
#if ENABLE_ARRAY

kvs_array_t global_array = {0};

int kvs_array_init(kvs_array_t *inst) {

	// @return: <0 error; =0 success; >0 undefined

	if (!inst) return -1;
	if (inst->table) {
		printf("table has alloc\n");
		return -1;
	}	
	inst->table = kvs_malloc(KVS_ARRAY_SIZE * sizeof(kvs_array_item_t));
	if (!inst->table) {
		return -1;
	}

	inst->pair_count = inst->total = 0;


	return 0;
}

void kvs_array_destory(kvs_array_t *inst) {

	if (!inst) return ;

	if (inst->table) {
		kvs_free(inst->table);
	}

}

int kvs_array_get(kvs_array_t *inst, char *key, unsigned int key_length, const char* *value, unsigned int* value_length) {

	// @return: <0 error; =0 find element; >0 element not exist

	if(value != NULL)*value = NULL;
	if(value_length != NULL)*value_length = 0;

	if (inst == NULL || key == NULL) return -1;

	int i = 0;
	for (i = 0;i < inst->total;i ++) {
		if (inst->table[i].key == NULL) {
			continue;
		}

		if (key_length == inst->table[i].key_length && strncmp(inst->table[i].key, key, key_length) == 0) {
			if(value != NULL)*value = inst->table[i].value;
			if(value_length != NULL)*value_length = inst->table[i].value_length;
			return 0;
		}
	}

	return 1;
}



/*
 * @return: <0, error; =0, success; >0, exist
 */

int kvs_array_set(kvs_array_t *inst, char *key, unsigned int key_length, char *value, unsigned int value_length) {

	if (inst == NULL || key == NULL || value == NULL) return -1;
	if (inst->total == KVS_ARRAY_SIZE) return -1;

	int if_exist = kvs_array_get(inst, key, key_length, NULL, NULL);
	if(if_exist == 0)return 1;

	char *kcopy = kvs_malloc(key_length + 1);
	if (kcopy == NULL) return -2;
	memset(kcopy, 0, key_length + 1);
	strncpy(kcopy, key, key_length);
	kcopy[key_length] = '\0';

	char *kvalue = kvs_malloc(value_length + 1);
	if (kvalue == NULL) return -2;
	memset(kvalue, 0, value_length + 1);
	strncpy(kvalue, value, value_length);
	kvalue[value_length] = '\0';

	int i = 0;
	for (i = 0;i < inst->total;i ++) {
		if (inst->table[i].key == NULL) {
			
			inst->table[i].key = kcopy;
			inst->table[i].value = kvalue;
			inst->table[i].key_length = key_length;
			inst->table[i].value_length = value_length;

			inst->pair_count ++;
			return 0;
		}
	}

	if (i == inst->total && i < KVS_ARRAY_SIZE) {

		inst->table[i].key = kcopy;
		inst->table[i].value = kvalue;
		inst->table[i].key_length = key_length;
		inst->table[i].value_length = value_length;
		inst->total ++;
		inst->pair_count ++;
	}

	return 0;
}



/*
 * @return < 0, error;  =0,  success; >0, no exist
 */

int kvs_array_del(kvs_array_t *inst, char *key, unsigned int key_length) {

	if (inst == NULL || key == NULL) return -1;

	int i = 0;
	for (i = 0;i < inst->total;i ++) {

		if (key_length == inst->table[i].key_length && strncmp(inst->table[i].key, key, key_length) == 0) {

			kvs_free(inst->table[i].key);
			inst->table[i].key = NULL;
			inst->table[i].key_length = 0;

			kvs_free(inst->table[i].value);
			inst->table[i].value = NULL;
			inst->table[i].value_length = 0;

			inst->pair_count --;
			return 0;
		}
	}

	return i;
}


/*
 * @return : < 0, error; =0, success; >0, no exist 
 */

int kvs_array_mod(kvs_array_t *inst, char *key, unsigned int key_length, char *value, unsigned int value_length) {

	if (inst == NULL || key == NULL || value == NULL) return -1;
// error: > 1024
	if (inst->pair_count == 0) {
		return KVS_ARRAY_SIZE;
	}
	

	int i = 0;
	for (i = 0;i < inst->total;i ++) {

		if (inst->table[i].key == NULL) {
			continue;
		}

		if (key_length == inst->table[i].key_length && strncmp(inst->table[i].key, key, key_length) == 0) {

			kvs_free(inst->table[i].value);

			char *kvalue = kvs_malloc(value_length + 1);
			if (kvalue == NULL) return -2;
			memset(kvalue, 0, value_length + 1);
			strncpy(kvalue, value, value_length);
			kvalue[value_length] = '\0';

			inst->table[i].value = kvalue;
			inst->table[i].value_length = value_length;

			return 0;
		}

	}

	return i;
}


/*
 * @return 0: exist, 1: no exist
 */
int kvs_array_exist(kvs_array_t *inst, char *key, unsigned int key_length) {

	if (!inst || !key) return -1;

	int is_exist = kvs_array_get(inst, key, key_length, NULL, NULL);
	if(is_exist == 0)return 1;
	else if(is_exist > 0)return 0;
	else return is_exist;
}


static void init_engine(void){
	kvs_array_init(&global_array);
}

static void destory_engine(void){
	kvs_array_destory(&global_array);
}

static int set(char *key, unsigned int key_length, char* value, unsigned int value_length){
	return kvs_array_set(&global_array, key, key_length, value, value_length);
}

static int get(char *key, unsigned int key_length, const char* *value, unsigned int* value_length){
	return kvs_array_get(&global_array, key, key_length, value, value_length);
}

static int mod(char *key, unsigned int key_length, char* value, unsigned int value_length){
	return kvs_array_mod(&global_array, key, key_length, value, value_length);
}

static int del(char *key, unsigned int key_length){
	return kvs_array_del(&global_array, key, key_length);
}

static int exist(char *key, unsigned int key_length){
	return kvs_array_exist(&global_array, key, key_length);
}

int array_traverse_save(FILE* file){
	if(file == NULL) return -1;
	kvs_array_item_t *array_item;
	for(int i = 0; i < global_array.total; i ++){
		array_item = global_array.table + i;
		if(array_item->key == NULL)continue;
		kvs_persis_save_pair(file, array_item->key, array_item->key_length, array_item->value, array_item->value_length, KVS_ENGINE_ARRAY);
	}
	return 0;
}

int array_load_kv(char *key, unsigned int key_length, char *value, unsigned int value_length){
	return set(key, key_length, value, value_length);
}

kvs_engine_t kvs_engine_array = {
	.init_engine = init_engine,
	.destory_engine = destory_engine,
	.set = set,
	.get = get,
	.mod = mod,
	.del = del,
	.exist = exist,
};
#endif