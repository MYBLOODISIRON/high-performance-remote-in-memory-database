#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include "testlib.h"

int main(int argc, char* argv[]){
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
        stat->n_fileds = 3;
        stat->cmd = "SET";
        stat->cmd_length = 3;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        if(0 != test(serverfd, &request, &expected_resp, 1, "SET")){
        }

        kvs_msg_request_destory(&request);
    }
    kvs_msg_request_init(&request);
    stat = kvs_msg_get_statements(1);
    stat->n_fileds = 1;
    stat->cmd = "SAVE";
    stat->cmd_length = 4;
    kvs_msg_request_attach_statements(&request, stat, 1);
    expected_resp = "OK";
    test(serverfd, &request, &expected_resp, 1, "SAVE");
    kvs_msg_request_destory(&request);

    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);

        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd = "HSET";
        stat->cmd_length = 4;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        if(0 != test(serverfd, &request, &expected_resp, 1, "HSET")){

        }

        kvs_msg_request_destory(&request);
    }
    kvs_msg_request_init(&request);
    stat = kvs_msg_get_statements(1);
    stat->n_fileds = 1;
    stat->cmd = "SAVE";
    stat->cmd_length = 4;
    kvs_msg_request_attach_statements(&request, stat, 1);
    expected_resp = "OK";
    test(serverfd, &request, &expected_resp, 1, "SAVE");
    kvs_msg_request_destory(&request);

    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);

        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd = "RSET";
        stat->cmd_length = 4;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        if(0 != test(serverfd, &request, &expected_resp, 1, "RSET")){

        }

        kvs_msg_request_destory(&request);
    }
    kvs_msg_request_init(&request);
    stat = kvs_msg_get_statements(1);
    stat->n_fileds = 1;
    stat->cmd = "SAVE";
    stat->cmd_length = 4;
    kvs_msg_request_attach_statements(&request, stat, 1);
    expected_resp = "OK";
    test(serverfd, &request, &expected_resp, 1, "SAVE");
    kvs_msg_request_destory(&request);
    close(serverfd);
    return 0;
}