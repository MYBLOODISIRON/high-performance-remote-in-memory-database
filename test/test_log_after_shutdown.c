#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"


int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);


    printf("[array]:\n");
    test(serverfd, "GET NAME", "WAW\r\n", "[array]:get");
    test(serverfd, "GET GENDER", "MAN\r\n", "[array]:get");
    test(serverfd, "GET HEIGHT", "180\r\n", "[array]:get");
    test(serverfd, "GET WEIGHT", "50KG\r\n", "[array]:get");
    printf("\n");

    printf("[hash]:\n");
    test(serverfd, "HGET NAME", "WAW\r\n", "[hash]:get");
    test(serverfd, "HGET GENDER", "MAN\r\n", "[hash]:get");
    test(serverfd, "HGET HEIGHT", "180\r\n", "[hash]:get");
    test(serverfd, "HGET WEIGHT", "50KG\r\n", "[hash]:get");
    printf("\n");

    printf("[rbtree]:\n");
    test(serverfd, "RGET NAME", "WAW\r\n", "[rbtree]:get");
    test(serverfd, "RGET GENDER", "MAN\r\n", "[rbtree]:get");
    test(serverfd, "RGET HEIGHT", "180\r\n", "[rbtree]:get");
    test(serverfd, "RGET WEIGHT", "50KG\r\n", "[rbtree]:get");
    printf("\n");

    close(serverfd);
    return 0;
}