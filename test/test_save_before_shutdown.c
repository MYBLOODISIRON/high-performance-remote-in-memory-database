#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "testlib.h"

int main(int argc, char* argv[]){
    int serverfd = connect_to_server(ip, port);

    printf("[array]:\n");
    test(serverfd, "SET CPU AMD","OK\r\n", "[array]:send message");
    test(serverfd, "SET PHONE VIVO", "OK\r\n", "[array]:send message");
    test(serverfd, "SET KEYBOARD CHERRY", "OK\r\n", "[array]:send message");
    test(serverfd, "SET EARPHONE VIVO", "OK\r\n", "[array]:send message");
    test(serverfd, "SAVE", "OK\r\n", "[array]:save");
    printf("\n");

    printf("[hash]:\n");
    test(serverfd, "HSET CPU AMD","OK\r\n", "[hash]:send message");
    test(serverfd, "HSET PHONE VIVO", "OK\r\n", "[hash]:send message");
    test(serverfd, "HSET KEYBOARD CHERRY", "OK\r\n", "[hash]:send message");
    test(serverfd, "HSET EARPHONE VIVO", "OK\r\n", "[hash]:send message");
    test(serverfd, "SAVE", "OK\r\n", "[hash]:save");
    printf("\n");

    printf("[rbtree]:\n");
    test(serverfd, "RSET CPU AMD","OK\r\n", "[rbtree]:send message");
    test(serverfd, "RSET PHONE VIVO", "OK\r\n", "[rbtree]:send message");
    test(serverfd, "RSET KEYBOARD CHERRY", "OK\r\n", "[rbtree]:send message");
    test(serverfd, "RSET EARPHONE VIVO", "OK\r\n", "[rbtree]:send message");
    test(serverfd, "SAVE", "OK\r\n", "[rbtree]:save");
    printf("\n");

    close(serverfd);
    return 0;
}