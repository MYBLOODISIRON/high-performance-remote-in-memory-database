#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"

int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);

    printf("[array]:\n");
    test(serverfd, "GET CPU", "AMD\r\n", "[array]:get");
    test(serverfd, "GET PHONE", "VIVO\r\n", "[array]:get");
    test(serverfd, "GET KEYBOARD", "CHERRY\r\n", "[array]:get");
    test(serverfd, "GET EARPHONE", "VIVO\r\n", "[array]:get");
    printf("\n");

    printf("[hash]:\n");
    test(serverfd, "HGET CPU", "AMD\r\n", "[hash]:get");
    test(serverfd, "HGET PHONE", "VIVO\r\n", "[hash]:get");
    test(serverfd, "HGET KEYBOARD", "CHERRY\r\n", "[hash]:get");
    test(serverfd, "HGET EARPHONE", "VIVO\r\n", "[hash]:get");
    printf("\n");

    printf("[rbtree]:\n");
    test(serverfd, "RGET CPU", "AMD\r\n", "[rbtree]:get");
    test(serverfd, "RGET PHONE", "VIVO\r\n", "[rbtree]:get");
    test(serverfd, "RGET KEYBOARD", "CHERRY\r\n", "[rbtree]:get");
    test(serverfd, "RGET EARPHONE", "VIVO\r\n", "[rbtree]:get");
    printf("\n");

    close(serverfd);
    return 0;
}