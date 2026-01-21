#ifndef __KVS_CONNECTION_H__
#define __KVS_CONNECTION_H__

#include <stdlib.h>
#include "kvs_ring_buffer.h"

#define KVS_MAX_CONNECTION 1048576

enum kvs_conn_buffer_type{
	KVS_CONN_BUFFER_TYPE_RECV_RING,
	KVS_CONN_BUFFER_TYPE_SEND_RING
};

typedef struct kvs_connection_s{
	int						fd;
	char					*recv_buffer;
	char					*send_buffer;
	int						recv_buffer_length;
	int						send_buffer_length;
	int						recv_msg_length;
	int						send_msg_length;
	kvs_ring_buffer_t 		recv_ring;
	kvs_ring_buffer_t		send_ring;
	kvs_resp_parser_t		resp_parser;
}kvs_connection_t;

extern kvs_connection_t* connections[KVS_MAX_CONNECTION];

extern kvs_connection_t*	kvs_get_connection			(int fd);
extern int					kvs_connection_erase		(int fd);
extern int 					kvs_connection_set_rbuffer	(kvs_connection_t *conn, size_t buffer_length);
extern int 					kvs_connection_set_sbuffer	(kvs_connection_t *conn, size_t buffer_length);

extern int					kvs_connection_append_data	(kvs_connection_t *conn, char *data, unsigned int length, enum kvs_conn_buffer_type which_buffer);
extern int 					kvs_connection_read_data	(kvs_connection_t *conn, unsigned  int length, char *read_buffer, enum kvs_conn_buffer_type which_buffer);
extern int 					kvs_connection_ring_forward	(kvs_connection_t *conn, unsigned int step, enum kvs_conn_buffer_type which_ring);
extern int 					kvs_connection_get_data_len	(kvs_connection_t *conn, enum kvs_conn_buffer_type which_buffer);


#endif