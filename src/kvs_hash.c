


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>

#include "kvs_engine_hash.h"
#include "memory_pool.h"

#if ENABLE_HASH
// Key, Value --> 
// Modify 



kvs_hash_t global_hash;


//Connection 
// 'C' + 'o' + 'n'
static int _hash(char *key, int size) {

	if (!key) return -1;

	int sum = 0;
	int i = 0;

	while (key[i] != 0) {
		sum += key[i];
		i ++;
	}

	int ret = sum % size;
	if(ret < 0)ret += size;
	return ret;
}

hashnode_t *_create_node(char *key, char *value) {

	hashnode_t *node = (hashnode_t*)kvs_malloc(sizeof(hashnode_t));
	if (!node) return NULL;
	
#if ENABLE_KEY_POINTER
	char *kcopy = kvs_malloc(strlen(key) + 1);
	if (kcopy == NULL) return NULL;
	memset(kcopy, 0, strlen(key) + 1);
	strncpy(kcopy, key, strlen(key));

	node->key = kcopy;

	char *kvalue = kvs_malloc(strlen(value) + 1);
	if (kvalue == NULL) { 
		kvs_free(kvalue);
		return NULL;
	}
	memset(kvalue, 0, strlen(value) + 1);
	strncpy(kvalue, value, strlen(value));

	node->value = kvalue;
	
#else
	strncpy(node->key, key, MAX_KEY_LEN);
	strncpy(node->value, value, MAX_VALUE_LEN);
#endif
	node->next = NULL;

	return node;
}


//
int kvs_hash_create(kvs_hash_t *hash) {

	if (!hash) return -1;

	hash->nodes = (hashnode_t**)kvs_malloc(sizeof(hashnode_t*) * MAX_TABLE_SIZE);
	if (!hash->nodes) return -1;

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
int kvs_hash_set(kvs_hash_t *hash, char *key, char *value) {

	if (!hash || !key || !value) return -1;

	int idx = _hash(key, MAX_TABLE_SIZE);
	hashnode_t *node = hash->nodes[idx];
#if 1
	while (node != NULL) {
		if (strcmp(node->key, key) == 0) { // exist
			return 1;
		}
		node = node->next;
	}
#endif

	hashnode_t *new_node = _create_node(key, value);
	new_node->next = hash->nodes[idx];
	hash->nodes[idx] = new_node;
	
	hash->count ++;

	return 0;
}


char * kvs_hash_get(kvs_hash_t *hash, char *key) {

	if (!hash || !key) return NULL;

	int idx = _hash(key, MAX_TABLE_SIZE);

	hashnode_t *node = hash->nodes[idx];

	while (node != NULL) {

		if (strcmp(node->key, key) == 0) {
			return node->value;
		}

		node = node->next;
	}

	return NULL;

}


int kvs_hash_mod(kvs_hash_t *hash, char *key, char *value) {

	if (!hash || !key) return -1;

	int idx = _hash(key, MAX_TABLE_SIZE);

	hashnode_t *node = hash->nodes[idx];

	while (node != NULL) {

		if (strcmp(node->key, key) == 0) {
			break;
		}

		node = node->next;
	}

	if (node == NULL) {
		return 1;
	}

	// node --> 
	kvs_free(node->value);

	char *kvalue = kvs_malloc(strlen(value) + 1);
	if (kvalue == NULL) return -2;
	memset(kvalue, 0, strlen(value) + 1);
	strncpy(kvalue, value, strlen(value));

	node->value = kvalue;
	
	return 0;
}

int kvs_hash_count(kvs_hash_t *hash) {
	return hash->count;
}

int kvs_hash_del(kvs_hash_t *hash, char *key) {
	if (!hash || !key) return -2;

	int idx = _hash(key, MAX_TABLE_SIZE);

	hashnode_t *head = hash->nodes[idx];
	if (head == NULL) return -1; // noexist
	// head node
	if (strcmp(head->key, key) == 0) {
		hashnode_t *tmp = head->next;
		hash->nodes[idx] = tmp;
		
		kvs_free(head);
		hash->count --;
		
		return 0;
	}

	hashnode_t *cur = head;
	while (cur->next != NULL) {
		if (strcmp(cur->next->key, key) == 0) break; // search node
		
		cur = cur->next;
	}

	if (cur->next == NULL) {
		
		return -1;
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


int kvs_hash_exist(kvs_hash_t *hash, char *key) {

	char *value = kvs_hash_get(hash, key);
	if (!value) return 1;

	return 0;
	
}

#if 0
int main() {

	kvs_hash_create(&hash);

	kvs_hash_set(&hash, "Teacher1", "King");
	kvs_hash_set(&hash, "Teacher2", "Darren");
	kvs_hash_set(&hash, "Teacher3", "Mark");
	kvs_hash_set(&hash, "Teacher4", "Vico");
	kvs_hash_set(&hash, "Teacher5", "Nick");

	char *value1 = kvs_hash_get(&hash, "Teacher1");
	printf("Teacher1 : %s\n", value1);

	int ret = kvs_hash_mod(&hash, "Teacher1", "King1");
	printf("mode Teacher1 ret : %d\n", ret);
	
	char *value2 = kvs_hash_get(&hash, "Teacher1");
	printf("Teacher2 : %s\n", value1);

	ret = kvs_hash_del(&hash, "Teacher1");
	printf("delete Teacher1 ret : %d\n", ret);

	ret = kvs_hash_exist(&hash, "Teacher1");
	printf("Exist Teacher1 ret : %d\n", ret);

	kvs_hash_destory(&hash);

	return 0;
}

#endif


static void init_engine(void* arg){
	kvs_hash_create(&global_hash);
}

static void destory_engine(void){
	kvs_hash_destory(&global_hash);
}

static int set(char *key, char *value){
	return kvs_hash_set(&global_hash, key, value);
}

static char* get(char *key){
	return kvs_hash_get(&global_hash, key);
}

static int mod(char *key, char *value){
	return kvs_hash_mod(&global_hash, key, value);
}

static int del(char *key){
	return kvs_hash_del(&global_hash, key);
}

static int exist(char *key){
	return kvs_hash_exist(&global_hash, key);
}

extern int save_kv_to_file(char *key, char *value, FILE* file);
extern int clean_log(char *path);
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
	clean_log(NULL);
	return 0;
}


static int load_from_file(char *path){
	if(path == NULL) path = "./data";
	FILE* file = fopen(path, "r");
	if(file == NULL){
		printf("load failed.\n");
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
		set(key, value);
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




#endif