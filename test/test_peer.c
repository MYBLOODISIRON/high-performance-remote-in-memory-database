#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"


char *servant_ip = "172.30.125.151";
unsigned short servant_port = 10000;

int main(int argc, char* argv[]){
    int masterfd = connect_to_server(ip, port);
    int servantfd = connect_to_server(servant_ip, servant_port);
    char send_buffer[1024];
    char resp_buffer[1024];
    int index = 0;

    printf("[array]:\n");
    for(index = 0; index < 10; index ++){
        sprintf(send_buffer, "SET KEY%d KEY%d", index, index);
        test(masterfd, send_buffer, "OK\r\n", "[array]:send to master");
    }
    printf("\n");
    for(index = 0; index < 10; index ++){
        sprintf(send_buffer, "GET KEY%d", index);
        sprintf(resp_buffer, "KEY%d\r\n", index);
        test(servantfd, send_buffer, resp_buffer, "[array]:get from servant");
    }
    printf("\n");



    printf("[hash]:\n");
    for(index = 0; index < 10; index ++){
        sprintf(send_buffer, "HSET KEY%d KEY%d", index, index);
        test(masterfd, send_buffer, "OK\r\n", "[hash]:send to master");
    }
    printf("\n");
    for(index = 0; index < 10; index ++){
        sprintf(send_buffer, "HGET KEY%d", index);
        sprintf(resp_buffer, "KEY%d\r\n", index);
        test(servantfd, send_buffer, resp_buffer, "[hash]:get from servant");
    }
    printf("\n");



    printf("[rbtree]:\n");
    for(index = 0; index < 10; index ++){
        sprintf(send_buffer, "RSET KEY%d KEY%d", index, index);
        test(masterfd, send_buffer, "OK\r\n", "[rbtree]:send to master");
    }
    printf("\n");
    for(index = 0; index < 10; index ++){
        sprintf(send_buffer, "RGET KEY%d", index);
        sprintf(resp_buffer, "KEY%d\r\n", index);
        test(servantfd, send_buffer, resp_buffer, "[rbtree]:get from servant");
    }
    printf("\n");



    close(masterfd);
    close(servantfd);
    return 0;
}