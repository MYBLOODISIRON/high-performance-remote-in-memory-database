#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"

int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);
    printf("[array]:\n");
    test(serverfd, "SET NAME WAW", "OK\r\n", "[array]:send message");
    test(serverfd, "SET GENDER MAN", "OK\r\n", "[array]:send message");
    test(serverfd, "SET HEIGHT 180", "OK\r\n", "[array]:send message");
    test(serverfd, "SET WEIGHT 50KG", "OK\r\n", "[array]:send message");
    printf("\n");

    printf("[hash]:\n");
    test(serverfd, "HSET NAME WAW", "OK\r\n", "[hash]:send message");
    test(serverfd, "HSET GENDER MAN", "OK\r\n", "[hash]:send message");
    test(serverfd, "HSET HEIGHT 180", "OK\r\n", "[hash]:send message");
    test(serverfd, "HSET WEIGHT 50KG", "OK\r\n", "[hash]:send message");
    printf("\n");


    printf("[rbtree]:\n");
    test(serverfd, "RSET NAME WAW", "OK\r\n", "[rbtree]:send message");
    test(serverfd, "RSET GENDER MAN", "OK\r\n", "[rbtree]:send message");
    test(serverfd, "RSET HEIGHT 180", "OK\r\n", "[rbtree]:send message");
    test(serverfd, "RSET WEIGHT 50KG", "OK\r\n", "[rbtree]:send message");
    printf("\n");

    close(serverfd);
    return 0;
}