#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"

int test_fundmental(int serverfd){
    test_fundmental_array(serverfd);
    test_fundmental_hash(serverfd);
    test_fundmental_rbtree(serverfd);
    return 0;
}

int main(int argc, char *argv[]){
	int serverfd = connect_to_server(ip, port);
	test_fundmental(serverfd);
	close(serverfd);
	return 0;
}