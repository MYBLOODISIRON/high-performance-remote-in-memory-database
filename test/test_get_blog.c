#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testlib.h"

int main(int argc, char *argv[]){
    if(argc < 2){
        printf("blog title is need.\n");
        return -1;
    }

    int serverfd = connect_to_server(ip, port);
    char *blog_title = argv[1];
    char blog_body[4096];
    char msg_buffer[128];
    int ret = 0;

    ret = sprintf(msg_buffer, "GET %s", blog_title);
    send_msg(serverfd, msg_buffer, ret + 1);
    recv_msg(serverfd, blog_body, 4096);
    printf("get from engine array, blog body is:\n%s\n", blog_body);

    ret = sprintf(msg_buffer, "HGET %s", blog_title);
    send_msg(serverfd, msg_buffer, ret + 1);
    recv_msg(serverfd, blog_body, 4096);
    printf("get from engine hash, blog body is:\n%s\n", blog_body);

    ret = sprintf(msg_buffer, "RGET %s", blog_title);
    send_msg(serverfd, msg_buffer, ret + 1);
    recv_msg(serverfd, blog_body, 4096);
    printf("get from engine rbtree, blog body is:\n%s\n", blog_body);
    return 0;
}