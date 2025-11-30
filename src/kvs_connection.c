#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kvs_connection.h"
#include "memory_pool.h"

kvs_connection_t * connections[KVS_MAX_CONNECTION];

int kvs_connection_init(kvs_connection_t *connection){
	if(connection == NULL) return -1;
	connection->fd = -1;
	connection->recv_buffer = connection->send_buffer = NULL;
	connection->recv_msg_length = connection->send_msg_length = 0;
	connection->recv_buffer_length = connection->send_buffer_length = 0;
	connection->conn_status = KVS_CONNECTION_STATUS_WAIT;
	connection->is_peer = 0;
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