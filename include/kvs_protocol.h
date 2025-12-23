#ifndef __KVS_PROTOCOL_H__
#define __KVS_PROTOCOL_H__

#define KVS_PROT_RESPS_SAPARATOR "\r\n"
int kvs_protocol_process_request(kvs_connection_t *conn);
#endif