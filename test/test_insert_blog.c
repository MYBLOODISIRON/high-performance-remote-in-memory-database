#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testlib.h"

int read_blog(char *blog_path, char *title, int title_blength, char *body, int body_blength){
    FILE *blog = fopen(blog_path, "r");

    fgets(title, title_blength, blog);
    int title_length = ftell(blog);
    title[title_length -1] = '\0';

    fseek(blog, 0, SEEK_END);
    int total_length = ftell(blog);
    fseek(blog, title_length, SEEK_SET);
    int body_length = total_length - title_length;

    fread(body, body_length, 1, blog);
    body[body_length] = '\0';

    fclose(blog);
    return 0;
}

int test_insert_blog(int serverfd, char *blog_path){
    char*msg_buffer = (char *)malloc(5093);
    char *title_buffer = (char*)malloc(64);
    char *body_buffer = (char*)malloc(4096);


    read_blog(blog_path, title_buffer, 64, body_buffer, 4096);

    int ret = 0;
    char recv[128];

    ret = sprintf(msg_buffer, "SET %s %s", title_buffer, body_buffer);
    send_msg(serverfd, msg_buffer, ret + 1);
    recv_msg(serverfd, recv, 128);
    printf("insert blog to engine array: %s\n", recv);

    ret = sprintf(msg_buffer, "HSET %s %s", title_buffer, body_buffer);
    send_msg(serverfd, msg_buffer, ret + 1);
    recv_msg(serverfd, recv, 128);
    printf("insert blog to engine hash: %s\n", recv);

    ret = sprintf(msg_buffer, "RSET %s %s", title_buffer, body_buffer);
    send_msg(serverfd, msg_buffer, ret + 1);
    recv_msg(serverfd, recv, 128);
    printf("insert blog to engine rbtree: %s\n", recv);


    free(msg_buffer);
    free(title_buffer);
    free(body_buffer);
    return 0;
}


int main(int argc, char *argv[]){
    if(argc < 2){
        printf("blog file path is needed.\n");
        return -1;
    }
    char *blog_path = argv[1];
    int serverfd = connect_to_server(ip, port);
    test_insert_blog(serverfd, blog_path);
    return 0;
}