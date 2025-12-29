#ifndef __TESTLIB_H__
#define __TESTLIB_H__
#include "kvs_msg.h"

extern char *ip;
extern unsigned short port;
extern char send_buffer[4096];
extern char recv_buffer[4096];
extern long time_used;

extern int connect_to_server(char *ip, unsigned short port);
extern int send_request(int server_fd, kvs_request_t *request);
extern int recv_response(int server_fd, kvs_responses_t *response);
extern int test(int server_fd, kvs_request_t* request, char* *expected_res,int n_res, char *test_name);
extern int test_noprint(int server_fd, kvs_request_t *request, char* *expected_res, int n_res, char *test_name);

extern int test_fundmental_array(int serverfd);
extern int test_fundmental_hash(int serverfd);
extern int test_fundmental_rbtree(int serverfd);

#endif