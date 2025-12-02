#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "memory_pool.h"
#include "kvs_engine.h"
#include "peer.h"
#include "kvs_connection.h"
#include "kvstore.h"




const char *command[] = {
	"SET", "GET", "DEL", "MOD", "EXIST",
	"RSET", "RGET","RDEL","RMOD","REXIST",
	"HSET", "HGET","HDEL","HMOD","HEXIST",
	"SAVE", "SERVANT"
};

enum {
	KVS_CMD_START = 0,
	// array
	KVS_CMD_SET = KVS_CMD_START,
	KVS_CMD_GET,
	KVS_CMD_DEL,
	KVS_CMD_MOD,
	KVS_CMD_EXIST,
	// // rbtree
	KVS_CMD_RSET,
	KVS_CMD_RGET,
	KVS_CMD_RDEL,
	KVS_CMD_RMOD,
	KVS_CMD_REXIST,
	// // hash
	KVS_CMD_HSET,
	KVS_CMD_HGET,
	KVS_CMD_HDEL,
	KVS_CMD_HMOD,
	KVS_CMD_HEXIST,

	KVS_CMD_SAVE,

	KVS_CMD_SERVANT,
	KVS_CMD_COUNT,
};



int kvs_split_token(char *msg, char *tokens[]) {

	if (msg == NULL || tokens == NULL) return -1;

	char* character = msg;
	char* filed = NULL;
	unsigned char cont = 0;

	while(*character == ' ' || *character == '\t' || *character == '\n'){
		character ++;
	}
	filed = character;
	while(*character != '\0'){
		if(*character == ' '){
			*character = '\0';
			cont = 1;
			break;
		}
		character ++;
	}
	tokens[0] = filed;
	if(cont == 0)return 1;

	cont = 0;
	character ++;
	while(*character == ' ' || *character == '\t' || *character == '\n'){
		character ++;
	}
	filed = character;
	if(*character == '"'){
		character ++;
		while(*character != '\0'){
			if(*character == '"'){
				if(*(character + 1) != '\0'){
					*(character+1) = '\0';
					cont = 1;
				}
			}
			character ++;
		}
		tokens[1] = filed;
		if(cont == 0)return 2;
	}
	else{
		while(*character != '\0'){
			if(*character == ' '){
				*character = '\0';
				cont = 1;
				break;
			}
			character ++;
		}
		if(*filed == '\0'){
			return 1;
		}
		else{
			tokens[1] = filed;
			if(cont == 0)return 2;
		}
	}

	cont = 0;
	character ++;
	while(*character == ' ' || *character == '\t' || *character == '\n'){
		character ++;
	}
	if(*character == '\0')return 2;
	else{
		tokens[2] = character;
		return 3;
	}
}


// SET Key Value
// tokens[0] : SET
// tokens[1] : Key
// tokens[2] : Value

char * kvs_filter_protocol(char **tokens, int count, int *response_length, int fd) {

	// if (tokens[0] == NULL || count == 0 || response == NULL) return -1;
	if(tokens[0] == NULL || count == 0 || response_length == NULL) return NULL;
	int cmd = KVS_CMD_START;
	for (cmd = KVS_CMD_START;cmd < KVS_CMD_COUNT;cmd ++) {
		if (strcmp(tokens[0], command[cmd]) == 0) {
			break;
		} 
	}

	char *response = NULL;
	int length = 0;
	int ret = 0;
	char *key = NULL;
	char *value = NULL;

	if(count > 1)
		key = tokens[1];
	if(count > 2)
		value = tokens[2];

	switch(cmd) {
	case KVS_CMD_SET:
		ret = kvs_engine_array.set(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_array.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_array.log(KVS_ENGINE_ARRAY_LOG_PATH, "SET", key, value);
			}
		} else {
			// length = sprintf(response, "EXIST\r\n");
			length = strlen("EXIST");
			response = "EXIST";
		} 
		
		break;
	case KVS_CMD_GET: {
		char *result = kvs_engine_array.get(key);
		if (result == NULL) {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		} else {
			// length = sprintf(response, "%s\r\n", result);
			length = strlen(result);
			response = result;
		}
		break;
	}
	case KVS_CMD_DEL:
		ret = kvs_engine_array.del(key);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_array.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_array.log(KVS_ENGINE_ARRAY_LOG_PATH, "DEL", key, NULL);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_MOD:
		ret = kvs_engine_array.mod(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_array.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_array.log(KVS_ENGINE_ARRAY_LOG_PATH, "MOD", key, value);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_EXIST:
		ret = kvs_engine_array.exist(key);
		if (ret == 0) {
			// length = sprintf(response, "EXIST\r\n");
			length = strlen("EXIST");
			response = "EXIST";
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;

	case KVS_CMD_SAVE:
		if(peer_flag == 0)
			ret = kvs_engine_save_data();
		else
			sync_to_other_peer(tokens[0], key, value, fd);
		if(ret == 0){
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
		}
		else{
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
		}
		break;
	case KVS_CMD_SERVANT:
		length = 0;
		response = "";
		set_peer(fd);
		break;
	// rbtree




	case KVS_CMD_RSET:
		ret = kvs_engine_rbtree.set(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_rbtree.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_rbtree.log(KVS_ENGINE_RBTREE_LOG_PATH, "RSET", key, value);
			}
		} else {
			// length = sprintf(response, "EXIST\r\n");
			length = strlen("EXIST");
			response = "EXIST";
		} 
		
		break;
	case KVS_CMD_RGET: {
		char *result = kvs_engine_rbtree.get(key);
		if (result == NULL) {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		} else {
			// length = sprintf(response, "%s\r\n", result);
			length = strlen(result);
			response = result;
		}
		break;
	}
	case KVS_CMD_RDEL:
		ret = kvs_engine_rbtree.del(key);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_rbtree.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_rbtree.log(KVS_ENGINE_RBTREE_LOG_PATH, "RDEL", key, NULL);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_RMOD:
		ret = kvs_engine_rbtree.mod(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_rbtree.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_rbtree.log(KVS_ENGINE_RBTREE_LOG_PATH, "RMOD", key, value);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_REXIST:
		ret = kvs_engine_rbtree.exist(key);
		if (ret == 0) {
			// length = sprintf(response, "EXIST\r\n");
			length = strlen("EXIST");
			response = "EXIST";
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
// #if ENABLE_RBTREE
// 	case KVS_CMD_RSET:
// 		ret = kvs_rbtree_set(&global_rbtree ,key, value);
// 		if (ret < 0) {
// 			length = sprintf(response, "ERROR\r\n");
// 		} else if (ret == 0) {
// 			length = sprintf(response, "OK\r\n");
// 		} else {
// 			length = sprintf(response, "EXIST\r\n");
// 		} 
		
// 		break;
// 	case KVS_CMD_RGET: {
// 		char *result = kvs_rbtree_get(&global_rbtree, key);
// 		if (result == NULL) {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		} else {
// 			length = sprintf(response, "%s\r\n", result);
// 		}
// 		break;
// 	}
// 	case KVS_CMD_RDEL:
// 		ret = kvs_rbtree_del(&global_rbtree ,key);
// 		if (ret < 0) {
// 			length = sprintf(response, "ERROR\r\n");
//  		} else if (ret == 0) {
// 			length = sprintf(response, "OK\r\n");
// 		} else {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		}
// 		break;
// 	case KVS_CMD_RMOD:
// 		ret = kvs_rbtree_mod(&global_rbtree ,key, value);
// 		if (ret < 0) {
// 			length = sprintf(response, "ERROR\r\n");
//  		} else if (ret == 0) {
// 			length = sprintf(response, "OK\r\n");
// 		} else {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		}
// 		break;
// 	case KVS_CMD_REXIST:
// 		ret = kvs_rbtree_exist(&global_rbtree ,key);
// 		if (ret == 0) {
// 			length = sprintf(response, "EXIST\r\n");
// 		} else {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		}
// 		break;
// #endif




case KVS_CMD_HSET:
		ret = kvs_engine_hash.set(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_hash.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_hash.log(KVS_ENGINE_HASH_LOG_PATH, "HSET", key, value);
			}
		} else {
			// length = sprintf(response, "EXIST\r\n");
			length = strlen("EXIST");
			response = "EXIST";
		} 
		
		break;
	case KVS_CMD_HGET: {
		char *result = kvs_engine_hash.get(key);
		if (result == NULL) {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		} else {
			// length = sprintf(response, "%s\r\n", result);
			length = strlen(result);
			response = result;
		}
		break;
	}
	case KVS_CMD_HDEL:
		ret = kvs_engine_hash.del(key);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_hash.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_hash.log(KVS_ENGINE_HASH_LOG_PATH, "HDEL", key, NULL);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_HMOD:
		ret = kvs_engine_hash.mod(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine_hash.status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine_hash.log(KVS_ENGINE_HASH_LOG_PATH, "HMOD", key, value);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_HEXIST:
		ret = kvs_engine_hash.exist(key);
		if (ret == 0) {
			// length = sprintf(response, "EXIST\r\n");
			length = strlen("EXIST");
			response = "EXIST";
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
// #if ENABLE_HASH
// 	case KVS_CMD_HSET:
// 		ret = kvs_hash_set(&global_hash ,key, value);
// 		if (ret < 0) {
// 			length = sprintf(response, "ERROR\r\n");
// 		} else if (ret == 0) {
// 			length = sprintf(response, "OK\r\n");
// 		} else {
// 			length = sprintf(response, "EXIST\r\n");
// 		} 
		
// 		break;
// 	case KVS_CMD_HGET: {
// 		char *result = kvs_hash_get(&global_hash, key);
// 		if (result == NULL) {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		} else {
// 			length = sprintf(response, "%s\r\n", result);
// 		}
// 		break;
// 	}
// 	case KVS_CMD_HDEL:
// 		ret = kvs_hash_del(&global_hash ,key);
// 		if (ret < 0) {
// 			length = sprintf(response, "ERROR\r\n");
//  		} else if (ret == 0) {
// 			length = sprintf(response, "OK\r\n");
// 		} else {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		}
// 		break;
// 	case KVS_CMD_HMOD:
// 		ret = kvs_hash_mod(&global_hash ,key, value);
// 		if (ret < 0) {
// 			length = sprintf(response, "ERROR\r\n");
//  		} else if (ret == 0) {
// 			length = sprintf(response, "OK\r\n");
// 		} else {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		}
// 		break;
// 	case KVS_CMD_HEXIST:
// 		ret = kvs_hash_exist(&global_hash ,key);
// 		if (ret == 0) {
// 			length = sprintf(response, "EXIST\r\n");
// 		} else {
// 			length = sprintf(response, "NO EXIST\r\n");
// 		}
// 		break;
// #endif

	default: 
		assert(0);
	}

	*response_length = length;
	return response;
}

int kvs_split_statement(char *msg, char *statements[]){
	if(msg == NULL || statements == NULL) return -1;
	int count = 0;
	char *statement = strtok(msg, KVS_STATEMENT_SEPARATOR);
	while(NULL != statement){
		statements[count ++] = statement;
		statement = strtok(NULL, KVS_STATEMENT_SEPARATOR);
	}

	return count;
}

/*
 * msg: request message
 * length: length of request message
 * response: need to send
 * @return : length of response
 */

int kvs_protocol(kvs_connection_t *conn) {
	
// SET Key Value
// GET Key
// DEL Key
	// if(conn == NULL)return -1;
	// char *msg = conn-> recv_buffer;
	// int length = conn-> recv_msg_length;

	// if(msg == NULL || length <= 0)return -1;
	// char *statements[KVS_MAX_STATEMENTS];
	// int statement_count = kvs_split_statement(msg, statements);
	// int token_count = 0;
	// char *tokens[KVS_MAX_TOKENS];

	// int response_length = 0;
	// char response_buffer[2048];
	// for(int i = 0; i < statement_count; i++){
	// 	char *statement = statements[i];
	// 	token_count = kvs_split_token(statement, tokens);
	// 	int length = kvs_filter_protocol(tokens, token_count, response_buffer);
	// 	sprintf(response + response_length, "%s", response_buffer);
	// 	response_length += length;
	// }

	// return response_length;

	if(conn == NULL)return -1;
	char *msg = conn -> recv_buffer;
	int msg_length = conn -> recv_msg_length;
	if(msg == NULL || msg_length <= 0)return -1;

	char *statements[KVS_MAX_STATEMENTS];
	int statement_count = kvs_split_statement(msg, statements);

	char *tokens[KVS_MAX_TOKENS];
	int token_count = 0;

	char *responses[KVS_MAX_STATEMENTS];
	memset(responses, 0, KVS_MAX_STATEMENTS * sizeof(char*));
	int total_response_length = 0;

	for (int i = 0; i < statement_count; i++){
		char *statement = statements[i];
		token_count = kvs_split_token(statement, tokens);
		int length = 0;
		char *partial_response = kvs_filter_protocol(tokens, token_count, &length, conn->fd);
		if(! is_peer(conn ->fd))
		{
			char *partial_response_buffer = (char*)kvs_malloc(length + 1);
			memcpy(partial_response_buffer, partial_response, length +1);
			responses[i] = partial_response_buffer;
			total_response_length += length;
		}
	}
	if(! is_peer(conn -> fd)){
		int send_buffer_length = total_response_length + 1 + strlen(KVS_RESPONSE_MSG_SEPARATOR)*statement_count;
		kvs_connection_set_sbuffer(conn, send_buffer_length);

		char **response = responses;
		char *write_location = conn -> send_buffer;
		while(*response != NULL){
			int reslength = sprintf(write_location, "%s"KVS_RESPONSE_MSG_SEPARATOR, *response);
			write_location += reslength;
			kvs_free(*response);
			*response = NULL;
			response ++;
		}
		conn -> send_msg_length = send_buffer_length;

	}
	return total_response_length;
}

int kvs_process_request(kvs_connection_t *conn){
	if(conn == NULL) return -1;
	kvs_protocol(conn);
	return 0;
}

