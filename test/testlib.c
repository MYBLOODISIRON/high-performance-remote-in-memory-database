#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "kvs_msg.h"


char *ip = "192.168.233.133";
unsigned short port = 9999;

char send_buffer[4096];
char recv_buffer[4096];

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


int send_request(int server_fd, kvs_request_t *request){
    if(server_fd < 0 || request ==NULL || request->statements == NULL) return -1;
    kvs_msg_request_construct(request, send_buffer, 4096);
    send(server_fd, send_buffer, request->msg_total_length, 0);
    return 0;
}


int recv_response(int server_fd, kvs_responses_t* response){
    if(server_fd < 0 || response == NULL)return -1;

    unsigned int msg_body_length = 0;
    recv(server_fd, &msg_body_length, 4, 0);
    msg_body_length = ntohl(msg_body_length);

    if(msg_body_length > 4096){
        printf("recv buffer is not sufficient.\n");
        return -2;
    }

    recv(server_fd, recv_buffer, msg_body_length, 0);
    unsigned int n_resp = ntohl(*((unsigned int*)recv_buffer));
    kvs_msg_response_set_meta(response, msg_body_length, n_resp);
    kvs_msg_responses_parser_resps(response, n_resp, recv_buffer + 4);

    return 0;
}

int test(int server_fd, kvs_request_t *request, char* *expected_res, int n_res, char *test_name){

    send_request(server_fd, request);
    kvs_responses_t resps;
    kvs_msg_responses_init(&resps);
    recv_response(server_fd, &resps);

    int error_flag = 0;
    for(int i = 0; i < n_res; i ++){
        kvs_response_t *resp = resps.resps + i;
        if(0 != strncmp(resp->resp, expected_res[i], resp->resp_len)){
            printf("FAILED: request %d, response is not expected.\n", i);
            printf("resp is: %s\n", resp->resp); 
            error_flag = 1;
        }
    }

    if(error_flag == 0){
        printf("PADDED: %s\n", test_name);
    }
    else{
        printf("FAILED: %s\n", test_name);
    }

    kvs_msg_responses_destory(&resps);
    return 0;
}


int test_fundmental_array(int server_fd){
    char *expected[9];
    kvs_request_t request;
    kvs_msg_request_init(&request);

    kvs_statement_t *stat = kvs_msg_get_statements(9);

    stat[0].n_fileds = 3;
    stat[0].cmd_length = 3;
    stat[0].cmd = "SET",
    stat[0].key_length = 7;
    stat[0].key = "Teacher";
    stat[0].value_length = 4;
    stat[0].value = "King";
    expected[0] = "OK";

    stat[1].n_fileds = 2;
    stat[1].cmd_length = 3;
    stat[1].cmd = "GET",
    stat[1].key_length = 7;
    stat[1].key = "Teacher";
    stat[1].value_length = 0;
    stat[1].value = NULL;
    expected[1] = "King";

    stat[2].n_fileds = 3;
    stat[2].cmd_length = 3;
    stat[2].cmd = "MOD",
    stat[2].key_length = 7;
    stat[2].key = "Teacher";
    stat[2].value_length = 6;
    stat[2].value = "Darren";
    expected[2] = "OK";

    stat[3].n_fileds = 2;
    stat[3].cmd_length = 3;
    stat[3].cmd = "GET",
    stat[3].key_length = 7;
    stat[3].key = "Teacher";
    stat[3].value_length = 0;
    stat[3].value = NULL;
    expected[3] = "Darren";

    stat[4].n_fileds = 2;
    stat[4].cmd_length = 5;
    stat[4].cmd = "EXIST",
    stat[4].key_length = 7;
    stat[4].key = "Teacher";
    stat[4].value_length = 0;
    stat[4].value = NULL;
    expected[4] = "EXIST";

    stat[5].n_fileds = 2;
    stat[5].cmd_length = 3;
    stat[5].cmd = "DEL",
    stat[5].key_length = 7;
    stat[5].key = "Teacher";
    stat[5].value_length = 0;
    stat[5].value = NULL;
    expected[5] = "OK";

    stat[6].n_fileds = 2;
    stat[6].cmd_length = 3;
    stat[6].cmd = "GET",
    stat[6].key_length = 7;
    stat[6].key = "Teacher";
    stat[6].value_length = 0;
    stat[6].value = NULL;
    expected[6] = "NOT EXIST";

    stat[7].n_fileds = 3;
    stat[7].cmd_length = 3;
    stat[7].cmd = "MOD",
    stat[7].key_length = 7;
    stat[7].key = "Teacher";
    stat[7].value_length = 4;
    stat[7].value = "King";
    expected[7] = "NOT EXIST";

    stat[8].n_fileds = 2;
    stat[8].cmd_length = 5;
    stat[8].cmd = "EXIST",
    stat[8].key_length = 7;
    stat[8].key = "Teacher";
    stat[8].value_length = 0;
    stat[8].value = NULL;
    expected[8] = "NOT EXIST";

    kvs_msg_request_attach_statements(&request, stat, 9);

    test(server_fd, &request, expected, 9, "test fundmental array");
    kvs_msg_request_destory(&request);
    return 0;
}


int test_fundmental_hash(int server_fd){
    char *expected[9];
    kvs_request_t request;
    kvs_msg_request_init(&request);

    kvs_statement_t *stat = kvs_msg_get_statements(9);

    stat[0].n_fileds = 3;
    stat[0].cmd_length = 4;
    stat[0].cmd = "HSET",
    stat[0].key_length = 7;
    stat[0].key = "Teacher";
    stat[0].value_length = 4;
    stat[0].value = "King";
    expected[0] = "OK";

    stat[1].n_fileds = 2;
    stat[1].cmd_length = 4;
    stat[1].cmd = "HGET",
    stat[1].key_length = 7;
    stat[1].key = "Teacher";
    stat[1].value_length = 0;
    stat[1].value = NULL;
    expected[1] = "King";

    stat[2].n_fileds = 3;
    stat[2].cmd_length = 4;
    stat[2].cmd = "HMOD",
    stat[2].key_length = 7;
    stat[2].key = "Teacher";
    stat[2].value_length = 6;
    stat[2].value = "Darren";
    expected[2] = "OK";

    stat[3].n_fileds = 2;
    stat[3].cmd_length = 4;
    stat[3].cmd = "HGET",
    stat[3].key_length = 7;
    stat[3].key = "Teacher";
    stat[3].value_length = 0;
    stat[3].value = NULL;
    expected[3] = "Darren";

    stat[4].n_fileds = 2;
    stat[4].cmd_length = 6;
    stat[4].cmd = "HEXIST",
    stat[4].key_length = 7;
    stat[4].key = "Teacher";
    stat[4].value_length = 0;
    stat[4].value = NULL;
    expected[4] = "EXIST";

    stat[5].n_fileds = 2;
    stat[5].cmd_length = 4;
    stat[5].cmd = "HDEL",
    stat[5].key_length = 7;
    stat[5].key = "Teacher";
    stat[5].value_length = 0;
    stat[5].value = NULL;
    expected[5] = "OK";

    stat[6].n_fileds = 2;
    stat[6].cmd_length = 4;
    stat[6].cmd = "HGET",
    stat[6].key_length = 7;
    stat[6].key = "Teacher";
    stat[6].value_length = 0;
    stat[6].value = NULL;
    expected[6] = "NOT EXIST";

    stat[7].n_fileds = 3;
    stat[7].cmd_length = 4;
    stat[7].cmd = "HMOD",
    stat[7].key_length = 7;
    stat[7].key = "Teacher";
    stat[7].value_length = 4;
    stat[7].value = "King";
    expected[7] = "NOT EXIST";

    stat[8].n_fileds = 2;
    stat[8].cmd_length = 6;
    stat[8].cmd = "HEXIST",
    stat[8].key_length = 7;
    stat[8].key = "Teacher";
    stat[8].value_length = 0;
    stat[8].value = NULL;
    expected[8] = "NOT EXIST";

    kvs_msg_request_attach_statements(&request, stat, 9);

    test(server_fd, &request, expected, 9, "test fundmental hash");
    kvs_msg_request_destory(&request);
    return 0;
}


int test_fundmental_rbtree(int server_fd){
    char *expected[9];
    kvs_request_t request;
    kvs_msg_request_init(&request);

    kvs_statement_t *stat = kvs_msg_get_statements(9);

    stat[0].n_fileds = 3;
    stat[0].cmd_length = 4;
    stat[0].cmd = "RSET",
    stat[0].key_length = 7;
    stat[0].key = "Teacher";
    stat[0].value_length = 4;
    stat[0].value = "King";
    expected[0] = "OK";

    stat[1].n_fileds = 2;
    stat[1].cmd_length = 4;
    stat[1].cmd = "RGET",
    stat[1].key_length = 7;
    stat[1].key = "Teacher";
    stat[1].value_length = 0;
    stat[1].value = NULL;
    expected[1] = "King";

    stat[2].n_fileds = 3;
    stat[2].cmd_length = 4;
    stat[2].cmd = "RMOD",
    stat[2].key_length = 7;
    stat[2].key = "Teacher";
    stat[2].value_length = 6;
    stat[2].value = "Darren";
    expected[2] = "OK";

    stat[3].n_fileds = 2;
    stat[3].cmd_length = 4;
    stat[3].cmd = "RGET",
    stat[3].key_length = 7;
    stat[3].key = "Teacher";
    stat[3].value_length = 0;
    stat[3].value = NULL;
    expected[3] = "Darren";

    stat[4].n_fileds = 2;
    stat[4].cmd_length = 6;
    stat[4].cmd = "REXIST",
    stat[4].key_length = 7;
    stat[4].key = "Teacher";
    stat[4].value_length = 0;
    stat[4].value = NULL;
    expected[4] = "EXIST";

    stat[5].n_fileds = 2;
    stat[5].cmd_length = 4;
    stat[5].cmd = "RDEL",
    stat[5].key_length = 7;
    stat[5].key = "Teacher";
    stat[5].value_length = 0;
    stat[5].value = NULL;
    expected[5] = "OK";

    stat[6].n_fileds = 2;
    stat[6].cmd_length = 4;
    stat[6].cmd = "RGET",
    stat[6].key_length = 7;
    stat[6].key = "Teacher";
    stat[6].value_length = 0;
    stat[6].value = NULL;
    expected[6] = "NOT EXIST";

    stat[7].n_fileds = 3;
    stat[7].cmd_length = 4;
    stat[7].cmd = "RMOD",
    stat[7].key_length = 7;
    stat[7].key = "Teacher";
    stat[7].value_length = 4;
    stat[7].value = "King";
    expected[7] = "NOT EXIST";

    stat[8].n_fileds = 2;
    stat[8].cmd_length = 6;
    stat[8].cmd = "REXIST",
    stat[8].key_length = 7;
    stat[8].key = "Teacher";
    stat[8].value_length = 0;
    stat[8].value = NULL;
    expected[8] = "NOT EXIST";

    kvs_msg_request_attach_statements(&request, stat, 9);

    test(server_fd, &request, expected, 9, "test fundmental rbtree");
    kvs_msg_request_destory(&request);
    return 0;
}

