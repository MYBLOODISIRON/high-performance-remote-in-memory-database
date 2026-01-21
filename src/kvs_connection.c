#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kvs_connection.h"
#include "memory_pool.h"
#include "kvs_ring_buffer.h"
#include "kvs_resp_parser.h"

kvs_connection_t * connections[KVS_MAX_CONNECTION];

int kvs_connection_init(kvs_connection_t *connection){
	if(connection == NULL) return -1;
	connection->fd = -1;
	connection->recv_buffer = NULL;
	connection->send_buffer = NULL;
	connection->recv_buffer_length = 0;
	connection->send_buffer_length = 0;
	connection->recv_msg_length = 0;
	connection->send_msg_length = 0;
	kvs_ring_buffer_init(&connection->recv_ring, 64);
	kvs_ring_buffer_init(&connection->send_ring, 64);
	kvs_resp_parser_init(&connection->resp_parser);
	return 0;
}

int kvs_connection_destory(kvs_connection_t *connection){
	if(connection == NULL)return -1;
	if(connection->recv_buffer != NULL)kvs_free(connection->recv_buffer);
	if(connection->send_buffer != NULL)kvs_free(connection->send_buffer);
	connection->fd = -1;
	connection->recv_buffer = NULL;
	connection->send_buffer = NULL;
	connection->recv_buffer_length = 0;
	connection->send_buffer_length = 0;
	connection->recv_msg_length = 0;
	connection->send_msg_length = 0;
	kvs_ring_buffer_destory(&connection->recv_ring);
	kvs_ring_buffer_destory(&connection->send_ring);
	kvs_resp_parser_destory(&connection->resp_parser);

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

int kvs_connection_append_data(kvs_connection_t *conn, char *data, unsigned int length, enum kvs_conn_buffer_type which_buffer){
	if(conn == NULL)return -1;
	kvs_ring_buffer_t *ring = NULL;
	if(which_buffer == KVS_CONN_BUFFER_TYPE_RECV_RING){
		ring = &conn->recv_ring;
	}
	else if(which_buffer == KVS_CONN_BUFFER_TYPE_SEND_RING){
		ring = &conn->send_ring;
	}
	else{
		return -2;
	}
	return kvs_ring_buffer_append(ring, data, length);
}

int kvs_connection_read_data(kvs_connection_t *conn, unsigned int length, char *read_buffer, enum kvs_conn_buffer_type which_buffer){
	if(conn == NULL) return -1;
	kvs_ring_buffer_t *ring = NULL;
	if(which_buffer == KVS_CONN_BUFFER_TYPE_RECV_RING){
		ring = &conn->recv_ring;
	}
	else if(which_buffer == KVS_CONN_BUFFER_TYPE_SEND_RING){
		ring = &conn->send_ring;
	}
	else{
		return -2;
	}
	return kvs_ring_buffer_read(ring, length, read_buffer);
}

int kvs_connection_ring_forward(kvs_connection_t *conn, unsigned int step, enum kvs_conn_buffer_type which_ring){
	if(conn == NULL) return -1;
	kvs_ring_buffer_t *ring = NULL;
	if(which_ring == KVS_CONN_BUFFER_TYPE_RECV_RING){
		ring = &conn->recv_ring;
	}
	else if(which_ring == KVS_CONN_BUFFER_TYPE_SEND_RING){
		ring = &conn->send_ring;
	}
	else{
		return -2;
	}
	return kvs_ring_buffer_forward(ring, step);
}

int kvs_connection_get_data_len(kvs_connection_t *conn, enum kvs_conn_buffer_type which_buffer){
	if(conn == NULL) return -1;
	kvs_ring_buffer_t *ring;
	if(which_buffer == KVS_CONN_BUFFER_TYPE_RECV_RING){
		ring = &conn->recv_ring;
	}
	else if(which_buffer == KVS_CONN_BUFFER_TYPE_SEND_RING){
		ring = &conn->send_ring;
	}
	else{
		return -2;
	}
	return kvs_ring_buffer_get_data_len(ring);
}