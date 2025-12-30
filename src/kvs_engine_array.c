#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include "kvs_engine_array.h"
#include "memory_pool.h"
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

/*

int save_kv_to_file(char *key, char*value, FILE*file){
	if(key == NULL || value == NULL || file == NULL){
		return -1;
	}
	int key_length = strlen(key);
	int value_length = strlen(value);
	int kv_length = key_length + value_length + 2;
	fwrite(&kv_length, 4, 1, file);
	fprintf(file, "%s %s\n", key, value);
	return 0;
}

static int save(char *path){
	if(path == NULL)
		path = "./data";
	FILE *file = fopen(path, "wb");
	if(file == NULL){
		printf("save failed.\n");
		return -1;
	}
	kvs_array_item_t *pair = NULL;
	for(int i = 0; i < global_array.total; i++){
		pair = global_array.table + i;
		if(pair->key == NULL) continue;

		save_kv_to_file(pair->key, pair->value, file);
	}
	fclose(file);
	return 0;
}


static int load_from_file(char *path){
	if(path == NULL) path = "./data";
	FILE* file = fopen(path, "rb");
	if(file == NULL){
		return -1;
	}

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

int cmd_log(char *path, char *cmd, char *key, char *value){
	if(cmd == NULL || key == NULL){
		printf("invalid cmd or value.\n");
		return -1;
	}
	if(value == NULL) value = "";
	if(path == NULL) path = "./log";
	
	int logfd = open(path, O_RDWR | O_APPEND | O_CREAT, 0644);
	if(logfd < 0){
		return -1;
	}

	int cmd_length = strlen(cmd) + strlen(key) + strlen(value) + 4;
	char *cmd_buffer = (char *)kvs_malloc(cmd_length);
	sprintf(cmd_buffer, "%s %s %s\n", cmd, key, value);
	write(logfd, &cmd_length, 4);
	write(logfd, cmd_buffer, cmd_length);
	kvs_free(cmd_buffer);

	close(logfd);
	return 0;
}

extern int kvs_split_token(char *msg, char *tokens[]);
extern char* kvs_filter_protocol(char **tokens, int count, int *response_length, int fd);
int recovery(char *path){
	if(path == NULL) path = "./log";
	kvs_engine->status |= KVS_ENGINE_STATUS_RECOVERING_MASK;
	FILE *log = fopen(path, "rb");
	if(log == NULL){
		kvs_engine->status &= ~(KVS_ENGINE_STATUS_RECOVERING_MASK);
		return -1;
	}

	char *response = NULL;
	int response_length = 0;
	int statement_length = 0;
	int token_count = 0;
	char *tokens[3];
	fread(&statement_length, 4, 1, log);
	while(0 == feof(log)){
		char *statement_buffer = kvs_malloc(statement_length);
		fread(statement_buffer, statement_length, 1, log);
		statement_buffer[statement_length - 1] = '\0';
		token_count = kvs_split_token(statement_buffer, tokens);
		response = kvs_filter_protocol(tokens, token_count, &response_length, 0);
		if(0 != strcmp(response, "OK")){
			printf("recovery failed.\n");
			goto free;
		}
		free:
		kvs_free(statement_buffer);
		fread(&statement_length, 4, 1, log);
	}

	fclose(log);
	kvs_engine->status &= ~(KVS_ENGINE_STATUS_RECOVERING_MASK);
	return 0;
}

int clean_log(char *path){

	if(path == NULL) path = "./log";
	int logfd = open(path, O_WRONLY | O_TRUNC | O_CREAT);
	if(logfd < 0){
		printf("clean log failed.\n");
		return -1;
	}
	close(logfd);
	return 0;
}

kvs_engine_t kvs_engine_array = {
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
kvs_engine_t kvs_engine_array = {
	.status = 0,
	.init_engine = init_engine,
	.destory_engine = destory_engine,
	.set = set,
	.get = get,
	.mod = mod,
	.del = del,
	.exist = exist,
};
#endif