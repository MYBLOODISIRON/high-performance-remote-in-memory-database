#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testlib.h"

int test_fundmental_array(int serverfd){
    test(serverfd, "SET Teacher King", "OK\r\n", "SET-Teacher");
	test(serverfd, "GET Teacher", "King\r\n", "GET-Teacher");
	test(serverfd, "MOD Teacher Darren", "OK\r\n", "MOD-Teacher");
	test(serverfd, "GET Teacher", "Darren\r\n", "GET-Teacher");
	test(serverfd, "EXIST Teacher", "EXIST\r\n", "EXIST-Teacher");
	test(serverfd, "DEL Teacher", "OK\r\n", "DEL-Teacher");
	test(serverfd, "GET Teacher", "NOT EXIST\r\n", "GET-Teacher");
	test(serverfd, "MOD Teacher KING", "NOT EXIST\r\n", "MOD-Teacher");
	test(serverfd, "EXIST Teacher", "NOT EXIST\r\n", "EXIST-Teacher");
    return 0;
}

int test_fundmental_hash(int serverfd){
    test(serverfd, "HSET Teacher King", "OK\r\n", "HSET-Teacher");
	test(serverfd, "HGET Teacher", "King\r\n", "HGET-Teacher");
	test(serverfd, "HMOD Teacher Darren", "OK\r\n", "HMOD-Teacher");
	test(serverfd, "HGET Teacher", "Darren\r\n", "HGET-Teacher");
	test(serverfd, "HEXIST Teacher", "EXIST\r\n", "HEXIST-Teacher");
	test(serverfd, "HDEL Teacher", "OK\r\n", "HDEL-Teacher");
	test(serverfd, "HGET Teacher", "NOT EXIST\r\n", "HGET-Teacher");
	test(serverfd, "HMOD Teacher KING", "NOT EXIST\r\n", "HMOD-Teacher");
	test(serverfd, "HEXIST Teacher", "NOT EXIST\r\n", "HEXIST-Teacher");
    return 0;
}


int test_fundmental_rbtree(int serverfd){
    test(serverfd, "RSET Teacher King", "OK\r\n", "RSET-Teacher");
	test(serverfd, "RGET Teacher", "King\r\n", "RGET-Teacher");
	test(serverfd, "RMOD Teacher Darren", "OK\r\n", "RMOD-Teacher");
	test(serverfd, "RGET Teacher", "Darren\r\n", "RGET-Teacher");
	test(serverfd, "REXIST Teacher", "EXIST\r\n", "REXIST-Teacher");
	test(serverfd, "RDEL Teacher", "OK\r\n", "RDEL-Teacher");
	test(serverfd, "RGET Teacher", "NOT EXIST\r\n", "RGET-Teacher");
	test(serverfd, "RMOD Teacher KING", "NOT EXIST\r\n", "RMOD-Teacher");
	test(serverfd, "REXIST Teacher", "NOT EXIST\r\n", "REXIST-Teacher");
    return 0;
}

int test_fundmental(int serverfd){
    test_fundmental_array(serverfd);
    test_fundmental_hash(serverfd);
    test_fundmental_rbtree(serverfd);
    return 0;
}

int main(int argc, char *argv[]){
	char *ip = "172.30.125.151";
	unsigned short port = 9999;
	int serverfd = connect_to_server(ip, port);
	test_fundmental(serverfd);
	return 0;
}