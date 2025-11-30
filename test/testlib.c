#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

char *ip = "172.30.125.151";
unsigned short port = 9999;

int connect_to_server(char *ip, unsigned short port){
    int serverfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip);
    addr.sin_port = htons(port);
    int ret = connect(serverfd, (struct sockaddr*)&addr, sizeof(struct sockaddr_in));
    if(ret != 0){
        perror("connect");
        return -1;
    }
    return serverfd;
}


int send_msg(int serverfd, char *msg, int msg_length){
    send(serverfd, &msg_length, 4, 0);
    send(serverfd, msg, msg_length, 0);
    return 0;
}

int recv_msg(int serverfd, char *msg_buffer, int buffer_length){
    int msg_length;
    recv(serverfd, &msg_length, 4, 0);
    if(msg_length > buffer_length){
        printf("buffer is too short.\n");
        return -1;
    }
    int recv_length = recv(serverfd, msg_buffer, buffer_length, 0);
    return recv_length;
}


int test(int serverfd, char *msg, char *correct_response, char *test_name){
    send_msg(serverfd, msg, strlen(msg)+1);
    char response[4096];
    recv_msg(serverfd, response, 4096);
    if(strcmp(response, correct_response) == 0){
        printf("PASSED: %s\n", test_name);
    }
    else{
        printf("FAILED: %s\n\tresponse: %s\n\tcorrect response: %s\n", test_name, response, correct_response);
        exit(-1);
    }

    return 0;
}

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