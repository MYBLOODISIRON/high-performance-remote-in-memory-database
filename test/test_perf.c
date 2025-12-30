#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include "testlib.h"


int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);
    int loop_count = 1000;

    kvs_request_t request;
    kvs_statement_t *stat;
    char key_buffer[256];
    char value_buffer[256];
    char *expected_resp;

    time_used = 0;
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
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "SET")){
        }

        kvs_msg_request_destory(&request);
    }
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
        test_noprint(serverfd, &request, &expected_resp, 1, "GET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd_length = 3;
        stat->cmd = "MOD";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", loop_count - i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        test_noprint(serverfd, &request, &expected_resp, 1, "MOD");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 3;
        stat->cmd = "GET";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        sprintf(value_buffer, "VALUE%d", loop_count - i);
        expected_resp = value_buffer;
        test_noprint(serverfd, &request, &expected_resp, 1, "GET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i< loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 5;
        stat->cmd = "EXIST";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "EXIST");

        kvs_msg_request_destory(&request);
    }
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
        expected_resp = "EXIST";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "SET")){
        }

        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd = "DEL";
        stat->cmd_length = 3;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = 0;
        stat->value = NULL;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "DEL")){

        }
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);

        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 3;
        stat->cmd = "GET";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "GET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd_length = 3;
        stat->cmd = "MOD";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", loop_count - i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "MOD");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i< loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 5;
        stat->cmd = "EXIST";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "EXIST");

        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd = "DEL";
        stat->cmd_length = 3;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = 0;
        stat->value = NULL;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "DEL")){

        }
        kvs_msg_request_destory(&request);
    }
    int time_used_array = time_used;


    time_used = 0;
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
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "HSET")){

        }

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
        test_noprint(serverfd, &request, &expected_resp, 1, "HGET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd_length = 4;
        stat->cmd = "HMOD";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", loop_count - i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        test_noprint(serverfd, &request, &expected_resp, 1, "HMOD");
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
        kvs_msg_request_attach_statements(&request, stat, 1);
        sprintf(value_buffer, "VALUE%d", loop_count - i);
        expected_resp = value_buffer;
        test_noprint(serverfd, &request, &expected_resp, 1, "HGET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i< loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 6;
        stat->cmd = "HEXIST";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "HEXIST");

        kvs_msg_request_destory(&request);
    }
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
        expected_resp = "EXIST";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "HSET")){
        }

        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd = "HDEL";
        stat->cmd_length = 4;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = 0;
        stat->value = NULL;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "HDEL")){

        }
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
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "HGET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd_length = 4;
        stat->cmd = "HMOD";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", loop_count - i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "HMOD");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i< loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 6;
        stat->cmd = "HEXIST";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "HEXIST");

        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd = "HDEL";
        stat->cmd_length = 4;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = 0;
        stat->value = NULL;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "HDEL")){

        }
        kvs_msg_request_destory(&request);
    }
    int time_used_hash = time_used;




    time_used = 0;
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
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "RSET")){

        }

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
        test_noprint(serverfd, &request, &expected_resp, 1, "RGET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd_length = 4;
        stat->cmd = "RMOD";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", loop_count - i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        test_noprint(serverfd, &request, &expected_resp, 1, "RMOD");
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
        kvs_msg_request_attach_statements(&request, stat, 1);
        sprintf(value_buffer, "VALUE%d", loop_count - i);
        expected_resp = value_buffer;
        test_noprint(serverfd, &request, &expected_resp, 1, "RGET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i< loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 6;
        stat->cmd = "REXIST";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "REXIST");

        kvs_msg_request_destory(&request);
    }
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
        expected_resp = "EXIST";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "RSET")){
        }

        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd = "RDEL";
        stat->cmd_length = 4;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = 0;
        stat->value = NULL;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "OK";
        if(0  != test_noprint(serverfd, &request, &expected_resp, 1, "RDEL"));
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
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "RGET");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 3;
        stat->cmd_length = 4;
        stat->cmd = "RMOD";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = sprintf(value_buffer, "VALUE%d", loop_count - i);
        stat->value = value_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "RMOD");
        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i< loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd_length = 6;
        stat->cmd = "REXIST";
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        test_noprint(serverfd, &request, &expected_resp, 1, "REXIST");

        kvs_msg_request_destory(&request);
    }
    for(int i = 0; i < loop_count; i ++){
        kvs_msg_request_init(&request);
        stat = kvs_msg_get_statements(1);
        stat->n_fileds = 2;
        stat->cmd = "RDEL";
        stat->cmd_length = 4;
        stat->key_length = sprintf(key_buffer, "KEY%d", i);
        stat->key = key_buffer;
        stat->value_length = 0;
        stat->value = NULL;
        kvs_msg_request_attach_statements(&request, stat, 1);
        expected_resp = "NOT EXIST";
        if(0 != test_noprint(serverfd, &request, &expected_resp, 1, "RDEL")){

        }
        kvs_msg_request_destory(&request);
    }
    int time_used_rbtree = time_used;


    printf("[array]:qps = %f\n", 11.0*loop_count*1000000/time_used_array);
    printf("[hash]:qps = %f\n", 11.0*loop_count*1000000/time_used_hash);
    printf("[rbtree]:qps = %f\n", 11.0*loop_count*1000000/time_used_rbtree);

    close(serverfd);
    return 0;
}