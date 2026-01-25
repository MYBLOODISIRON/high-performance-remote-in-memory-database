#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#include <hiredis/hiredis.h>
#include "testlib.h"


char *ip = "192.168.233.133";
unsigned short port = 9999;

char send_buffer[4096];
char recv_buffer[4096];

#define TIME_SUB_US(tv1, tv2)  ((tv1.tv_sec - tv2.tv_sec) * 1000000 + (tv1.tv_usec - tv2.tv_usec))
long time_used = 0;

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
    int recvd_len = 0;
    int left_len = msg_body_length;
    while(recvd_len < msg_body_length){
        recvd_len += recv(server_fd, recv_buffer + recvd_len, left_len, 0);
        left_len = msg_body_length - recvd_len;
    }



    unsigned int n_resp = ntohl(*((unsigned int*)recv_buffer));
    recv_buffer[msg_body_length] = '\0';
    kvs_msg_response_set_meta(response, msg_body_length, n_resp);
    kvs_msg_responses_parser_resps(response, n_resp, recv_buffer + 4);

    return 0;
}

int test(int server_fd, kvs_request_t *request, char* *expected_res, int n_res, char *test_name){

    printf("\n-- TEST START: %s\n", test_name);
    struct timeval start, end;
    gettimeofday(&start, NULL);
    send_request(server_fd, request);
    kvs_responses_t resps;
    kvs_msg_responses_init(&resps);
    recv_response(server_fd, &resps);
    gettimeofday(&end, NULL);
    time_used += TIME_SUB_US(end, start);

    int error_flag = 0;
    for(int i = 0; i < n_res; i ++){
            if(request->statements[i].n_fileds == 3)printf("\"%s %s %s\".\n", request->statements[i].cmd, request->statements[i].key, request->statements[i].value);
            else if(request->statements[i].n_fileds == 2)printf("\"%s %s\"\n", request->statements[i].cmd, request->statements[i].key);
            else if(request->statements[i].n_fileds == 1)printf(" \"%s\"\n", request->statements[i].cmd);
        kvs_response_t *resp = resps.resps + i;
        if(0 != strncmp(resp->resp, expected_res[i], resp->resp_len)){
            if(request->statements[i].n_fileds == 3)printf("FAILED: response of \"%s %s %s\" is not expected.\n", request->statements[i].cmd, request->statements[i].key, request->statements[i].value);
            else if(request->statements[i].n_fileds == 2)printf("FAILED: response of \"%s %s\" is not expected.\n", request->statements[i].cmd, request->statements[i].key);
            else if(request->statements[i].n_fileds == 1)printf("FAILED: response of \"%s\" is not expected.\n", request->statements[i].cmd);
            printf("response is \"%s\"\n", resp->resp);
            printf("expected response is \"%s\"\n", expected_res[i]);
            error_flag = 1;
        }
        else{
            printf("PASSED: %s\n", request->statements[i].cmd);
        }
    }

    kvs_msg_responses_destory(&resps);
    printf("-- TEST END: %s\n", test_name);
    if(error_flag == 0){
        printf("PADDED: %s\n\n", test_name);
        return 0;
    }
    else{
        printf("FAILED: %s\n\n", test_name);
        return -1;
    }
}

int test_noprint(int server_fd, kvs_request_t *request, char* *expected_res, int n_res, char *test_name){

    struct timeval start, end;
    gettimeofday(&start, NULL);
    send_request(server_fd, request);
    kvs_responses_t resps;
    kvs_msg_responses_init(&resps);
    recv_response(server_fd, &resps);
    gettimeofday(&end, NULL);
    time_used += TIME_SUB_US(end, start);

    int error_flag = 0;
    for(int i = 0; i < n_res; i ++){
        kvs_response_t *resp = resps.resps + i;
        if(0 != strncmp(resp->resp, expected_res[i], resp->resp_len)){
            if(request->statements[i].n_fileds == 3)printf("FAILED: response of \"%s %s %s\" is not expected.\n", request->statements[i].cmd, request->statements[i].key, request->statements[i].value);
            else if(request->statements[i].n_fileds == 2)printf("FAILED: response of \"%s %s\" is not expected.\n", request->statements[i].cmd, request->statements[i].key);
            else if(request->statements[i].n_fileds == 1)printf("FAILED: response of \"%s\" is not expected.\n", request->statements[i].cmd);
            printf("response is \"%s\"\n", resp->resp);
            printf("expected response is \"%s\"\n", expected_res[i]);
            error_flag = 1;
        }
    }
    kvs_msg_responses_destory(&resps);
    if(error_flag == 0)return 0;
    else return -1;
}


int test_fundmental_array(int server_fd){
    char *expected[13];
    kvs_request_t request;
    kvs_msg_request_init(&request);

    kvs_statement_t *stat = kvs_msg_get_statements(13);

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

    stat[9].n_fileds = 2;
    stat[9].cmd_length = 3;
    stat[9].cmd = "DEL";
    stat[9].key_length = 7;
    stat[9].key = "Teacher";
    stat[9].value_length = 0;
    stat[9].value = NULL;
    expected[9] = "NOT EXIST";


    stat[10].n_fileds = 3;
    stat[10].cmd_length = 3;
    stat[10].cmd = "SET",
    stat[10].key_length = 7;
    stat[10].key = "Teacher";
    stat[10].value_length = 4;
    stat[10].value = "King";
    expected[10] = "OK";

    stat[11].n_fileds = 3;
    stat[11].cmd_length = 3;
    stat[11].cmd = "SET",
    stat[11].key_length = 7;
    stat[11].key = "Teacher";
    stat[11].value_length = 4;
    stat[11].value = "King";
    expected[11] = "EXIST";


    stat[12].n_fileds = 2;
    stat[12].cmd_length = 3;
    stat[12].cmd = "DEL",
    stat[12].key_length = 7;
    stat[12].key = "Teacher";
    stat[12].value_length = 0;
    stat[12].value = NULL;
    expected[12] = "OK";

    kvs_msg_request_attach_statements(&request, stat, 13);

    test(server_fd, &request, expected, 13, "test fundmental array");
    kvs_msg_request_destory(&request);
    return 0;
}


int test_fundmental_hash(int server_fd){
    char *expected[13];
    kvs_request_t request;
    kvs_msg_request_init(&request);

    kvs_statement_t *stat = kvs_msg_get_statements(13);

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


    stat[9].n_fileds = 2;
    stat[9].cmd_length = 4;
    stat[9].cmd = "HDEL";
    stat[9].key_length = 7;
    stat[9].key = "Teacher";
    stat[9].value_length = 0;
    stat[9].value = NULL;
    expected[9] = "NOT EXIST";


    stat[10].n_fileds = 3;
    stat[10].cmd_length = 4;
    stat[10].cmd = "HSET",
    stat[10].key_length = 7;
    stat[10].key = "Teacher";
    stat[10].value_length = 4;
    stat[10].value = "King";
    expected[10] = "OK";

    stat[11].n_fileds = 3;
    stat[11].cmd_length = 4;
    stat[11].cmd = "HSET",
    stat[11].key_length = 7;
    stat[11].key = "Teacher";
    stat[11].value_length = 4;
    stat[11].value = "King";
    expected[11] = "EXIST";


    stat[12].n_fileds = 2;
    stat[12].cmd_length = 4;
    stat[12].cmd = "HDEL",
    stat[12].key_length = 7;
    stat[12].key = "Teacher";
    stat[12].value_length = 0;
    stat[12].value = NULL;
    expected[12] = "OK";


    kvs_msg_request_attach_statements(&request, stat, 13);

    test(server_fd, &request, expected, 13, "test fundmental hash");
    kvs_msg_request_destory(&request);
    return 0;
}


int test_fundmental_rbtree(int server_fd){
    char *expected[13];
    kvs_request_t request;
    kvs_msg_request_init(&request);

    kvs_statement_t *stat = kvs_msg_get_statements(13);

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



    stat[9].n_fileds = 2;
    stat[9].cmd_length = 4;
    stat[9].cmd = "RDEL";
    stat[9].key_length = 7;
    stat[9].key = "Teacher";
    stat[9].value_length = 0;
    stat[9].value = NULL;
    expected[9] = "NOT EXIST";


    stat[10].n_fileds = 3;
    stat[10].cmd_length = 4;
    stat[10].cmd = "RSET",
    stat[10].key_length = 7;
    stat[10].key = "Teacher";
    stat[10].value_length = 4;
    stat[10].value = "King";
    expected[10] = "OK";

    stat[11].n_fileds = 3;
    stat[11].cmd_length = 4;
    stat[11].cmd = "RSET",
    stat[11].key_length = 7;
    stat[11].key = "Teacher";
    stat[11].value_length = 4;
    stat[11].value = "King";
    expected[11] = "EXIST";


    stat[12].n_fileds = 2;
    stat[12].cmd_length = 4;
    stat[12].cmd = "RDEL",
    stat[12].key_length = 7;
    stat[12].key = "Teacher";
    stat[12].value_length = 0;
    stat[12].value = NULL;
    expected[12] = "OK";



    kvs_msg_request_attach_statements(&request, stat, 13);

    test(server_fd, &request, expected, 13, "test fundmental rbtree");
    kvs_msg_request_destory(&request);
    return 0;
}


int test_resp(redisContext *c, char *command, char *expected_reply, char *test_name){
    redisReply *reply = NULL;
    struct timeval start, end;
    gettimeofday(&start, NULL);
    reply = redisCommand(c, command);
    gettimeofday(&end, NULL);
    time_used += TIME_SUB_US(end, start);


    printf("\n-- TEST START: %s\n", test_name);
    if(0 == strcmp(reply->str, expected_reply)){
        printf("PASSED: %s\n", command);
    }
    else{
        printf("FAILED: reply of \"%s\" is not expected.\n", command);
        printf("reply is \"%s\".\n", reply->str);
        printf("expected reply is \"%s\".\n", expected_reply);
    }


    printf("-- TEST END: %s\n", test_name);
    freeReplyObject(reply);
    return 0;
}


int test_resp_no_print(redisContext *c, char *command, char *expected_reply, char *test_name){
    redisReply *reply = NULL;
    struct timeval start, end;
    gettimeofday(&start, NULL);
    reply = redisCommand(c, command);
    gettimeofday(&end, NULL);
    time_used += TIME_SUB_US(end, start);

    if(0 != strcmp(expected_reply, reply->str)){
        printf("FAILED: reply of \"%s\" is not expected.\n", command);
        printf("reply is \"%s\".\n", reply->str);
        printf("expected reply is \"%s\".\n", expected_reply);
    }

    freeReplyObject(reply);
    return 0;
}


int test_fundmental_resp_array(redisContext *c){
    printf("[array] start:\n");
    test_resp(c, "SET Teacher King", "OK", "test fundmental set");
    test_resp(c, "SET Teacher king", "EXIST", "test fundmenatl set");
    test_resp(c, "GET Teacher", "King", "test fundmental get");
    test_resp(c, "MOD Teacher Darren", "OK", "test fundmental mod");
    test_resp(c, "GET Teacher", "Darren", "test fundmental get");
    test_resp(c, "EXIST Teacher", "EXIST", "test fundmental exist");
    test_resp(c, "DEL Teacher", "OK", "test fundmental del");
    test_resp(c, "GET Teacher", "NOT EXIST", "test fundmental get");
    test_resp(c, "MOD Teacher King", "NOT EXIST", "test fundmental mod");
    test_resp(c, "EXIST Teacher", "NOT EXIST", "test fundmental exist");
    test_resp(c, "DEL Teacher", "NOT EXIST", "test fundmental del");
    printf("[array] end\n");
    return 0;
}

int test_fundmental_resp_hash(redisContext *c){
    printf("[hash] start:\n");
    test_resp(c, "HSET Teacher King", "OK", "test fundmental set");
    test_resp(c, "HSET Teacher king", "EXIST", "test fundmenatl set");
    test_resp(c, "HGET Teacher", "King", "test fundmental get");
    test_resp(c, "HMOD Teacher Darren", "OK", "test fundmental mod");
    test_resp(c, "HGET Teacher", "Darren", "test fundmental get");
    test_resp(c, "HEXIST Teacher", "EXIST", "test fundmental exist");
    test_resp(c, "HDEL Teacher", "OK", "test fundmental del");
    test_resp(c, "HGET Teacher", "NOT EXIST", "test fundmental get");
    test_resp(c, "HMOD Teacher King", "NOT EXIST", "test fundmental mod");
    test_resp(c, "HEXIST Teacher", "NOT EXIST", "test fundmental exist");
    test_resp(c, "HDEL Teacher", "NOT EXIST", "test fundmental del");
    printf("[hash] end\n");
    return 0;
}

int test_fundmental_resp_rbtree(redisContext *c){
    printf("[rbtree] start:\n");
    test_resp(c, "RSET Teacher King", "OK", "test fundmental set");
    test_resp(c, "RSET Teacher king", "EXIST", "test fundmenatl set");
    test_resp(c, "RGET Teacher", "King", "test fundmental get");
    test_resp(c, "RMOD Teacher Darren", "OK", "test fundmental mod");
    test_resp(c, "RGET Teacher", "Darren", "test fundmental get");
    test_resp(c, "REXIST Teacher", "EXIST", "test fundmental exist");
    test_resp(c, "RDEL Teacher", "OK", "test fundmental del");
    test_resp(c, "RGET Teacher", "NOT EXIST", "test fundmental get");
    test_resp(c, "RMOD Teacher King", "NOT EXIST", "test fundmental mod");
    test_resp(c, "REXIST Teacher", "NOT EXIST", "test fundmental exist");
    test_resp(c, "RDEL Teacher", "NOT EXIST", "test fundmental del");
    printf("[rbtree] end\n");
    return 0;
}

int test_fundmental_resp_array_no_print(redisContext *c){
    test_resp_no_print(c, "SET Teacher King", "OK", "test fundmental set");
    test_resp_no_print(c, "SET Teacher king", "EXIST", "test fundmenatl set");
    test_resp_no_print(c, "GET Teacher", "King", "test fundmental get");
    test_resp_no_print(c, "MOD Teacher Darren", "OK", "test fundmental mod");
    test_resp_no_print(c, "GET Teacher", "Darren", "test fundmental get");
    test_resp_no_print(c, "EXIST Teacher", "EXIST", "test fundmental exist");
    test_resp_no_print(c, "DEL Teacher", "OK", "test fundmental del");
    test_resp_no_print(c, "GET Teacher", "NOT EXIST", "test fundmental get");
    test_resp_no_print(c, "MOD Teacher King", "NOT EXIST", "test fundmental mod");
    test_resp_no_print(c, "EXIST Teacher", "NOT EXIST", "test fundmental exist");
    test_resp_no_print(c, "DEL Teacher", "NOT EXIST", "test fundmental del");
    return 0;
}

int test_fundmental_resp_hash_no_print(redisContext *c){
    test_resp_no_print(c, "HSET Teacher King", "OK", "test fundmental set");
    test_resp_no_print(c, "HSET Teacher king", "EXIST", "test fundmenatl set");
    test_resp_no_print(c, "HGET Teacher", "King", "test fundmental get");
    test_resp_no_print(c, "HMOD Teacher Darren", "OK", "test fundmental mod");
    test_resp_no_print(c, "HGET Teacher", "Darren", "test fundmental get");
    test_resp_no_print(c, "HEXIST Teacher", "EXIST", "test fundmental exist");
    test_resp_no_print(c, "HDEL Teacher", "OK", "test fundmental del");
    test_resp_no_print(c, "HGET Teacher", "NOT EXIST", "test fundmental get");
    test_resp_no_print(c, "HMOD Teacher King", "NOT EXIST", "test fundmental mod");
    test_resp_no_print(c, "HEXIST Teacher", "NOT EXIST", "test fundmental exist");
    test_resp_no_print(c, "HDEL Teacher", "NOT EXIST", "test fundmental del");
    return 0;
}

int test_fundmental_resp_rbtree_no_print(redisContext *c){
    test_resp_no_print(c, "RSET Teacher King", "OK", "test fundmental set");
    test_resp_no_print(c, "RSET Teacher king", "EXIST", "test fundmenatl set");
    test_resp_no_print(c, "RGET Teacher", "King", "test fundmental get");
    test_resp_no_print(c, "RMOD Teacher Darren", "OK", "test fundmental mod");
    test_resp_no_print(c, "RGET Teacher", "Darren", "test fundmental get");
    test_resp_no_print(c, "REXIST Teacher", "EXIST", "test fundmental exist");
    test_resp_no_print(c, "RDEL Teacher", "OK", "test fundmental del");
    test_resp_no_print(c, "RGET Teacher", "NOT EXIST", "test fundmental get");
    test_resp_no_print(c, "RMOD Teacher King", "NOT EXIST", "test fundmental mod");
    test_resp_no_print(c, "REXIST Teacher", "NOT EXIST", "test fundmental exist");
    test_resp_no_print(c, "RDEL Teacher", "NOT EXIST", "test fundmental del");
    return 0;
}

int read_blog(char *blog_path, char *title, int title_blength, char *body, int body_blength){
    FILE *blog = fopen(blog_path, "r");

    fgets(title, title_blength, blog);
    int title_length = ftell(blog);
    title[title_length -1] = '\0';

    fseek(blog, 0, SEEK_END);
    int total_length = ftell(blog);
    fseek(blog, title_length, SEEK_SET);
    int body_length = total_length - title_length;

    fread(body, body_length, 1, blog);
    body[body_length] = '\0';

    fclose(blog);
    return 0;
}