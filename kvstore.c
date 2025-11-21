#include "kvstore.h"



#include <jemalloc/jemalloc.h>

kvs_connection_t * connections[KVS_MAX_CONNECTION];
#if ENABLE_ARRAY
extern kvs_array_t global_array;
#endif

#if ENABLE_RBTREE
extern kvs_rbtree_t global_rbtree;
#endif

#if ENABLE_HASH
extern kvs_hash_t global_hash;
#endif

void *kvs_malloc(size_t size) {
	#if MP == MP_MY_MP
	return mp_malloc(&global_mp, size);
	#elif MP == MP_SYSTEM
	return malloc(size);
	#elif MP == MP_JEMALLOC
	return je_malloc(size);
	#endif
}

int kvs_free(void *ptr) {
	#if MP == MP_MY_MP
	return mp_free(&global_mp, ptr);
	#elif MP == MP_SYSTEM
	free(ptr);
	return 0;
	#elif MP == MP_JEMALLOC
	je_free(ptr);	
	return 0;
	#endif
}

kvs_engine_t *kvs_engine;

const char *command[] = {
	"SET", "GET", "DEL", "MOD", "EXIST","SAVE","MASTER","SERVANT"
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
	// KVS_CMD_RSET,
	// KVS_CMD_RGET,
	// KVS_CMD_RDEL,
	// KVS_CMD_RMOD,
	// KVS_CMD_REXIST,
	// // hash
	// KVS_CMD_HSET,
	// KVS_CMD_HGET,
	// KVS_CMD_HDEL,
	// KVS_CMD_HMOD,
	// KVS_CMD_HEXIST,
	KVS_CMD_SAVE,
	KVS_CMD_MASTER,
	KVS_CMD_SERVANT,
	KVS_CMD_COUNT,
};



const char *response[] = {

};
#define KVS_ENGINE_ARRAY 0
#define KVS_ENGINE_RBTREE 1
#define KVS_ENGINE_HASH 2


int kvs_connection_init(kvs_connection_t *connection){
	if(connection == NULL) return -1;
	connection->fd = -1;
	connection->recv_buffer = connection->send_buffer = NULL;
	connection->recv_msg_length = connection->send_msg_length = 0;
	connection->recv_buffer_length = connection->send_buffer_length = 0;
	connection->conn_status = KVS_CONNECTION_STATUS_WAIT;
	return 0;
}

int kvs_connection_destory(kvs_connection_t *connection){
	if(connection == NULL)return -1;
	if(connection->recv_buffer != NULL)kvs_free(connection->recv_buffer);
	if(connection->send_buffer != NULL)kvs_free(connection->send_buffer);
	return 0;
}

kvs_connection_t* kvs_get_connection(int fd){
	if(fd < 0)return NULL;
	kvs_connection_t* conn = connections[fd];
	if(conn == NULL){
		conn = kvs_malloc(sizeof(kvs_connection_t));
		if(conn != NULL){
			kvs_connection_init(conn);
			conn -> fd = fd;
			connections[fd] = conn;
			return conn;
		}
		return NULL;
	}
	return conn;
}

int kvs_connection_erase(int fd){
	if(fd < 0) return -1;
	kvs_connection_t *conn = connections[fd];
	if(conn != NULL){
		kvs_connection_destory(conn);
		kvs_free(conn);
		connections[fd] = NULL;
	}
	return 0;
}

int kvs_connection_set_rbuffer(kvs_connection_t *conn, size_t buffer_length){
	if(conn == NULL || buffer_length <= 0)return -1;
	if(conn -> recv_buffer == NULL){
		char *buffer = kvs_malloc(buffer_length);
		if(buffer == NULL) return -1;
		conn -> recv_buffer = buffer;
		conn -> recv_buffer_length = buffer_length;
	}
	else{
		if(conn -> recv_buffer_length >= buffer_length)return 0;
		else{
			kvs_free(conn -> recv_buffer);
			char *new_buffer = kvs_malloc(buffer_length);
			if(new_buffer == NULL)return -1;
			conn ->recv_buffer = new_buffer;
			conn -> recv_buffer_length = buffer_length;
		}
	}
	conn -> recv_msg_length = 0;
	return 0;
}

int kvs_connection_set_sbuffer(kvs_connection_t *conn, size_t buffer_length){
	if(conn == NULL || buffer_length <= 0)return -1;
	if(conn -> send_buffer == NULL){
		char *buffer = kvs_malloc(buffer_length);
		if(buffer == NULL) return -1;
		conn -> send_buffer = buffer;
		conn -> send_buffer_length = buffer_length;
	}
	else{
		if(conn -> send_buffer_length >= buffer_length) return 0;
		else{
			kvs_free(conn -> send_buffer);
			char *new_buffer = kvs_malloc(buffer_length);
			if(new_buffer == NULL)return -1;
			conn -> send_buffer = new_buffer;
			conn -> send_buffer_length = buffer_length;
		}
	}
	conn -> send_msg_length = 0;
	return 0;
}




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

int kvs_split_token(char *msg, char *tokens[]) {

	if (msg == NULL || tokens == NULL) return -1;

	int idx = 0;
	char *token = strtok(msg, " ");
	while(token != NULL){
		tokens[idx++] = token;
		if(idx < 2)
			token = strtok(NULL, " ");
		else
			token = strtok(NULL, "@@@@");
	}
	return idx;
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
		ret = kvs_engine->set(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine->status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine->log(NULL, "SET", key, value);
			}
		} else {
			// length = sprintf(response, "EXIST\r\n");
			length = strlen("EXIST");
			response = "EXIST";
		} 
		
		break;
	case KVS_CMD_GET: {
		char *result = kvs_engine->get(key);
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
		ret = kvs_engine->del(key);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine->status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine->log(NULL, "DEL", key, NULL);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_MOD:
		ret = kvs_engine->mod(key, value);
		if (ret < 0) {
			// length = sprintf(response, "ERROR\r\n");
			length = strlen("ERROR");
			response = "ERROR";
 		} else if (ret == 0) {
			// length = sprintf(response, "OK\r\n");
			length = strlen("OK");
			response = "OK";
			if(! (kvs_engine->status & KVS_ENGINE_STATUS_RECOVERING_MASK)){
				sync_to_other_peer(tokens[0], key, value, fd);
				if(peer_flag == 0)
				kvs_engine->log(NULL, "MOD", key, value);
			}
		} else {
			// length = sprintf(response, "NO EXIST\r\n");
			length = strlen("NOT EXIST");
			response = "NOT EXIST";
		}
		break;
	case KVS_CMD_EXIST:
		ret = kvs_engine->exist(key);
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
			ret = kvs_engine->save(NULL);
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


int init_kvengine(void) {

#if ENABLE_ARRAY
	memset(&global_array, 0, sizeof(kvs_array_t));
	kvs_engine_array.init_engine(NULL);
	#endif

#if ENABLE_RBTREE
	memset(&global_rbtree, 0, sizeof(kvs_rbtree_t));
	kvs_rbtree_create(&global_rbtree);
#endif

#if ENABLE_HASH
	memset(&global_hash, 0, sizeof(kvs_hash_t));
	kvs_hash_create(&global_hash);
#endif

	return 0;
}

void dest_kvengine(void) {
#if ENABLE_ARRAY
	kvs_engine_array.destory_engine();
#endif
#if ENABLE_RBTREE
	kvs_rbtree_destory(&global_rbtree);
#endif
#if ENABLE_HASH
	kvs_hash_destory(&global_hash);
#endif

}

/*
 * [1] is port
 * [2] is engine flag: 0 array; 1 rbtree; 2 hash;
 * [3] is peer flag: 0 master; 1 servant;
 * [4] is master_address
 * [5] is masteer_port
*/

int main(int argc, char *argv[]) {
	if(argc < 3){
		printf("port and engine is nessary.\n");
		exit(-1);
	}
	int port = atoi(argv[1]);
	int engine = atoi(argv[2]);
	if(argv[3] != NULL)
		peer_flag = atoi(argv[3]);
	if(peer_flag == 1){
		if(argc < 6){
			printf("peer flag is set, master address and port is nessary.\n");
			exit(-1);
		}
		master_address = argv[4];
		master_port = atoi(argv[5]);
	}
	mp_init(&global_mp);
	select_kvs_engine(engine);
	kvs_engine->init_engine(NULL);
	kvs_engine->load_from_file(NULL);
	kvs_engine->recovery(NULL);
#if (NETWORK_SELECT == NETWORK_REACTOR)
	reactor_start(port, kvs_protocol);  //
#elif (NETWORK_SELECT == NETWORK_PROACTOR)
	ntyco_start(port, kvs_protocol);
#elif (NETWORK_SELECT == NETWORK_NTYCO)
	proactor_start(port, kvs_protocol);
#endif

	kvs_engine->destory_engine();
	mp_destory(&global_mp);
}
