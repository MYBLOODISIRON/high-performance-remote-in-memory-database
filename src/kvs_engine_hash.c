#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#include "kvs_persis.h"
#include "kvs_config.h"
#include "kvs_engine_hash.h"
#include "memory_pool.h"

#if ENABLE_HASH
// Key, Value --> 
// Modify 



kvs_hash_t global_hash;


//Connection 
// 'C' + 'o' + 'n'
static int _hash(char *key, unsigned int key_length, int size) {

	if (!key) return -1;

	int sum = 0;
	int i = 0;
	for(i = 0; i < key_length; i++){
		sum += key[i];
	}


	int ret = sum % size;
	if(ret < 0)ret += size;
	return ret;
}

hashnode_t *_create_node(char *key, unsigned int key_length, char *value, unsigned int value_length) {

	hashnode_t *node = (hashnode_t*)kvs_malloc(sizeof(hashnode_t));
	if (!node) return NULL;
	
	char *kcopy = kvs_malloc(key_length + 1);
	if (kcopy == NULL) return NULL;
	memset(kcopy, 0, key_length + 1);
	strncpy(kcopy, key, key_length);
	kcopy[key_length] = '\0';

	node->key = kcopy;

	char *kvalue = kvs_malloc(value_length + 1);
	if (kvalue == NULL) { 
		kvs_free(kcopy);
		return NULL;
	}
	memset(kvalue, 0, value_length + 1);
	strncpy(kvalue, value, value_length);
	kvalue[value_length] = '\0';

	node->value = kvalue;
	
	node->key_length = key_length;
	node->value_length = value_length;

	node->next = NULL;

	return node;
}


//
int kvs_hash_init(kvs_hash_t *hash) {

	if (!hash) return -1;

	hash->nodes = (hashnode_t**)kvs_malloc(sizeof(hashnode_t*) * MAX_TABLE_SIZE);
	if (!hash->nodes) return -1;
	memset(hash->nodes, 0, sizeof(hashnode_t*) * MAX_TABLE_SIZE);

	hash->max_slots = MAX_TABLE_SIZE;
	hash->count = 0; 

	return 0;
}

// 
void kvs_hash_destory(kvs_hash_t *hash) {

	if (!hash) return;

	int i = 0;
	for (i = 0;i < hash->max_slots;i ++) {
		hashnode_t *node = hash->nodes[i];

		while (node != NULL) { // error

			hashnode_t *tmp = node;
			node = node->next;
			hash->nodes[i] = node;
			
			kvs_free(tmp);
			
		}
	}

	kvs_free(hash->nodes);
	
}

// 5 + 2

// mp
int kvs_hash_set(kvs_hash_t *hash, char *key, unsigned int key_length, char *value, unsigned int value_length) {

	if (!hash || !key || !value) return -1;

	int idx = _hash(key, key_length, MAX_TABLE_SIZE);
	hashnode_t *node = hash->nodes[idx];
#if 1
	while (node != NULL) {
		if (key_length == node->key_length && strncmp(node->key, key, key_length) == 0) { // exist
			return 1;
		}
		node = node->next;
	}
#endif

	hashnode_t *new_node = _create_node(key, key_length, value, value_length);
	new_node->next = hash->nodes[idx];
	hash->nodes[idx] = new_node;
	
	hash->count ++;

	return 0;
}


int kvs_hash_get(kvs_hash_t *hash, char *key, unsigned int key_length, const char* *value, unsigned int *value_length) {

	// @return: <0 error; =0 element exist; >0 element not exist
	if(value != NULL) *value = NULL;
	if(value_length != NULL) *value_length = 0;
	if (!hash || !key) return -1;

	int idx = _hash(key, key_length, MAX_TABLE_SIZE);

	hashnode_t *node = hash->nodes[idx];

	while (node != NULL) {

		if (key_length == node->key_length && strncmp(node->key, key, key_length) == 0) {
			if(value != NULL)*value = node->value;
			if(value_length != NULL)*value_length = node->value_length;
			return 0;
		}

		node = node->next;
	}

	return 1;

}


int kvs_hash_mod(kvs_hash_t *hash, char *key, unsigned int key_length, char *value, unsigned int value_length) {

	if (!hash || !key) return -1;

	int idx = _hash(key, key_length, MAX_TABLE_SIZE);

	hashnode_t *node = hash->nodes[idx];

	while (node != NULL) {

		if (key_length == node->key_length && strncmp(node->key, key, key_length) == 0) {
			break;
		}

		node = node->next;
	}

	if (node == NULL) {
		return 1;
	}

	// node --> 
	kvs_free(node->value);

	char *kvalue = kvs_malloc(value_length + 1);
	if (kvalue == NULL) return -2;
	memset(kvalue, 0, value_length + 1);
	strncpy(kvalue, value, value_length);
	kvalue[value_length] = '\0';

	node->value = kvalue;
	node->value_length = value_length;
	return 0;
}

int kvs_hash_pair_count(kvs_hash_t *hash) {
	return hash->count;
}

int kvs_hash_del(kvs_hash_t *hash, char *key, unsigned int key_length) {
	if (!hash || !key) return -2;

	int idx = _hash(key, key_length, MAX_TABLE_SIZE);

	hashnode_t *head = hash->nodes[idx];
	if (head == NULL) return 1; // noexist
	// head node
	if (key_length == head->key_length && strncmp(head->key, key, key_length) == 0) {
		hashnode_t *tmp = head->next;
		hash->nodes[idx] = tmp;
		
		kvs_free(head);
		hash->count --;
		
		return 0;
	}

	hashnode_t *cur = head;
	while (cur->next != NULL) {
		if (key_length == cur->next->key_length && strncmp(cur->next->key, key, key_length) == 0) break; // search node
		
		cur = cur->next;
	}

	if (cur->next == NULL) {
		
		return 1;
	}

	hashnode_t *tmp = cur->next;
	cur->next = tmp->next;
#if ENABLE_KEY_POINTER
	kvs_free(tmp->key);
	kvs_free(tmp->value);
#endif
	kvs_free(tmp);
	
	hash->count --;

	return 0;
}


int kvs_hash_exist(kvs_hash_t *hash, char *key, unsigned int key_length) {

	if(hash == NULL || key == NULL) return -1;
	int is_exist = kvs_hash_get(hash, key, key_length, NULL, NULL);
	if (!is_exist) return 1;
	else if(is_exist > 0)return 0;
	else return is_exist;

}


static void init_engine(void){
	kvs_hash_init(&global_hash);
}

static void destory_engine(void){
	kvs_hash_destory(&global_hash);
}

static int set(char *key, unsigned int key_length, char *value, unsigned int value_length){
	return kvs_hash_set(&global_hash, key, key_length, value, value_length);
}

static int get(char *key, unsigned int key_length, const char** value, unsigned int* value_length){
	return kvs_hash_get(&global_hash, key, key_length, value, value_length);
}

static int mod(char *key,unsigned int key_length, char *value, unsigned int value_length){
	return kvs_hash_mod(&global_hash, key, key_length, value, value_length);
}

static int del(char *key, unsigned int key_length){
	return kvs_hash_del(&global_hash, key, key_length);
}

static int exist(char *key, unsigned int key_length){
	return kvs_hash_exist(&global_hash, key, key_length);
}

static int hash_traverse_save(FILE* file){
	if(file == NULL) return -1;
	hashnode_t** bucket = global_hash.nodes;
	for(int i = 0; i < MAX_TABLE_SIZE; i ++){
		hashnode_t *node = *(bucket + i);
		while(node != NULL){
			char *key = node->key;
			char *value = node->value;
			unsigned int key_length = node->key_length;
			unsigned int value_length = node->value_length;
			if(key == NULL || value ==NULL)continue;
			kvs_persis_save_kv(file, key, key_length, value, value_length);
			node = node->next;
		}
	}
	return 0;
}

static int save(){
	if(global_config.data_path[0] != '\0'){
		char file_path_name[256];
		mkdir(global_config.data_path, 0755);
		sprintf(file_path_name, "%s%s", global_config.data_path, KVS_ENGINE_HASH_DATA_FILE_NAME);
		kvs_persis_save(file_path_name, hash_traverse_save);
		return 0;
	}
	else{
		kvs_persis_save(KVS_ENGINE_HASH_DATA_FILE_NAME, hash_traverse_save);
		return 0;
	}
}

static int load(){
	if(global_config.data_path[0] != '\0'){
		char file_path_name[256];
		sprintf(file_path_name, "%s%s", global_config.data_path, KVS_ENGINE_HASH_DATA_FILE_NAME);
		kvs_persis_load(file_path_name, set);
		return 0;
	}
	else{
		kvs_persis_load(KVS_ENGINE_HASH_DATA_FILE_NAME, set);
		return 0;
	}
}

/*
extern int save_kv_to_file(char *key, char *value, FILE* file);
static int save(char *path){
	if(path == NULL) path = "./data";
	FILE *file = fopen(path, "w");
	if(file == NULL){
		printf("save failed.\n");
		return -1;
	}


	hashnode_t* *bucket = global_hash.nodes;
	for(int i = 0; i < MAX_TABLE_SIZE; i++){
		hashnode_t* node = *(bucket+i);
		while(node != NULL){
			char *key = node->key;
			char *value = node->value;
			node = node->next;
			if(key == NULL || value == NULL){
				continue;
			}
			// fputs(key, file);
			// fputs("::", file);
			// fputs(value, file);
			// fputs("\n", file);
			save_kv_to_file(key,value, file);
		}
	}


	fclose(file);
	return 0;
}


static int load_from_file(char *path){
	if(path == NULL) path = "./data";
	FILE* file = fopen(path, "r");
	if(file == NULL){
		return -1;
	}
	// char buffer[LINE_MAX];
	// while(NULL != fgets(buffer, LINE_MAX, file)){
	// 	int length = strlen(buffer);
	// 	buffer[length -1] = '\0';
	// 	char *key = strtok(buffer, "::");
	// 	char *value = strtok(NULL, "::");
	// 	if(key == NULL || value == NULL) continue;
	// 	set(key, value);
	// }


	int kv_length = 0;
	fread(&kv_length, 4, 1, file);
	while(0 == feof(file)){
		char *buffer = kvs_malloc(kv_length);
		fread(buffer, kv_length, 1, file);
		buffer[kv_length - 1] = '\0';
		char *key = strtok(buffer, " ");
		char *value = buffer + strlen(key) + 1;
		set(key, 0, value, 0);
		kvs_free(buffer);
		fread(&kv_length, 4, 1, file);
	}
	fclose(file);
	return 0;
}

extern int cmd_log(char *path, char *cmd, char *key, char *value);
extern int recovery(char *path);
kvs_engine_t kvs_engine_hash = {
	.status = 0,
	.init_engine = init_engine,
	.destory_engine = destory_engine,
	.set = set,
	.get = get,
	.mod = mod,
	.del = del,
	.exist = exist,
	.save = save,
	.load_from_file = load_from_file,
	.log = cmd_log,
	.recovery = recovery,
};
*/
kvs_engine_t kvs_engine_hash = {
	.status = 0,
	.init_engine = init_engine,
	.destory_engine = destory_engine,
	.set = set,
	.get = get,
	.mod = mod,
	.del = del,
	.exist = exist,
	.save = save,
	.load = load,
};
#endif