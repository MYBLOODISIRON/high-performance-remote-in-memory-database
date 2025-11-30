#ifndef __KVS_CONNECTION_H__
#define __KVS_CONNECTION_H__

#include <stdlib.h>

#define KVS_CONNECTION_STATUS_WAIT				0
#define KVS_CONNECTION_STATUS_PCKLEN_RECVD		1
#define KVS_CONNECTION_STATUS_REQUEST_PROCESSED 2
#define KVS_CONNECTION_STATUS_RESLEN_SEND 		4
#define KVS_CONNECTION_STATUS_SEND_MSG_LENGTH_NEXT 	KVS_CONNECTION_STATUS_REQUEST_PROCESSED
#define KVS_CONNECTION_STATUS_SEND_MSG_NEXT 		KVS_CONNECTION_STATUS_RESLEN_SEND
#define KVS_CONNECTION_STATUS_RECV_MSG_LENGTH_NEXT 	KVS_CONNECTION_STATUS_WAIT
#define KVS_CONNECTION_STATUS_RECV_MSG_NEXT 		KVS_CONNECTION_STATUS_PCKLEN_RECVD
#define KVS_MAX_CONNECTION 1048576

typedef struct kvs_connection_s{
	int fd;
	char *recv_buffer, *send_buffer;
	int recv_msg_length, send_msg_length, recv_buffer_length, send_buffer_length;
	int conn_status;
	unsigned char is_peer;
}kvs_connection_t;

extern kvs_connection_t* connections[KVS_MAX_CONNECTION];

extern int kvs_connection_init(kvs_connection_t * connection);
extern int kvs_connection_destory(kvs_connection_t *connection);
extern kvs_connection_t* kvs_get_connection(int fd);
extern int kvs_connection_erase(int fd);
extern int kvs_connection_set_rbuffer(kvs_connection_t *conn, size_t buffer_length);
extern int kvs_connection_set_sbuffer(kvs_connection_t *conn, size_t buffer_length);
extern int kvs_process_request(kvs_connection_t *conn);

#endif