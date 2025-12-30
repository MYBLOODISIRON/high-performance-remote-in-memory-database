#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"

int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);

    int loop_count = 1000;

    kvs_request_t request;
    kvs_statement_t *stat;
    char key_buffer[256];
    char value_buffer[256];
    char *expected_resp;
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);

        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 3;
        stat->cmd = "GET";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        sprintf(value_buffer, "VALUE%d", i);
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = value_buffer;
        test(serverfd, &request, &expected_resp, 1, "GET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);

        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 4;
        stat->cmd = "HGET";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        sprintf(value_buffer, "VALUE%d", i);
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = value_buffer;
        test(serverfd, &request, &expected_resp, 1, "HGET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);

        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 4;
        stat->cmd = "RGET";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        sprintf(value_buffer, "VALUE%d", i);
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = value_buffer;
        test(serverfd, &request, &expected_resp, 1, "RGET");
        kvs_msg_request_destory(&request);
    }


    close(serverfd);
    return 0;
}