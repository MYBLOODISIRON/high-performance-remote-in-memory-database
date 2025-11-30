#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>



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
    int msg_length = recv_msg(serverfd, response, 4096);
    if(strcmp(response, correct_response) == 0){
        printf("PASSED: %s\n", test_name);
    }
    else{
        printf("FAILED: %s\n\tresponse: %s\n\tcorrect response: %s\n", test_name, response, correct_response);
        exit(-1);
    }

    return 0;
}

