#ifndef __TESTLIB_H__
#define __TESTLIB_H__

extern char *ip;
extern unsigned short port;


extern int connect_to_server(char *ip, unsigned short port);
extern int send_msg(int serverfd, char *msg, int msg_length);
extern int recv_msg(int serverfd, char *msg_buffer, int buffer_length);
extern int test(int serverfd, char *msg, char *correct_response, char *test_name);

extern int test_fundmental_array(int serverfd);
extern int test_fundmental_hash(int serverfd);
extern int test_fundmental_rbtree(int serverfd);

#endif