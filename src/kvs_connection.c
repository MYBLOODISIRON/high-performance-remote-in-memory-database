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
	connection->protocol = KVS_CONN_PROT_NON;
	kvs_ring_buffer_init(&connection->recv_ring, 64);
	kvs_ring_buffer_init(&connection->send_ring, 64);
	kvs_resp_parser_init(&connection->resp_parser);
	return 0;
}

int kvs_connection_destory(kvs_connection_t *connection){
	if(connection == NULL)return -1;
	connection->fd = -1;
	connection->protocol = KVS_CONN_PROT_NON;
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