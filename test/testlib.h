#ifndef __TESTLIB_H__
#define __TESTLIB_H__

extern int connect_to_server(char *ip, unsigned short port);
extern int send_msg(int serverfd, char *msg, int msg_length);
extern int recv_msg(int serverfd, char *msg_buffer, int buffer_length);
extern int test(int serverfd, char *msg, char *correct_response, char *test_name);

#endif