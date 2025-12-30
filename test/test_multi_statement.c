#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"


int test_multi_stat_array(int server_fd, int loop_count){

    kvs_request_t request;
    kvs_msg_request_init(&request);
    kvs_statement_t *stat = kvs_msg_get_statements(13 * loop_count);
    char *expected[256];
    for (int i = 0; i < loop_count; i++){

    stat[i * 13 + 0].n_fileds = 3;
    stat[i * 13 + 0].cmd_length = 3;
    stat[i * 13 + 0].cmd = "SET",
    stat[i * 13 + 0].key_length = 7;
    stat[i * 13 + 0].key = "Teacher";
    stat[i * 13 + 0].value_length = 4;
    stat[i * 13 + 0].value = "King";
    expected[i * 13 + 0] = "OK";

    stat[i * 13 + 1].n_fileds = 2;
    stat[i * 13 + 1].cmd_length = 3;
    stat[i * 13 + 1].cmd = "GET",
    stat[i * 13 + 1].key_length = 7;
    stat[i * 13 + 1].key = "Teacher";
    stat[i * 13 + 1].value_length = 0;
    stat[i * 13 + 1].value = NULL;
    expected[i * 13 + 1] = "King";

    stat[i * 13 + 2].n_fileds = 3;
    stat[i * 13 + 2].cmd_length = 3;
    stat[i * 13 + 2].cmd = "MOD",
    stat[i * 13 + 2].key_length = 7;
    stat[i * 13 + 2].key = "Teacher";
    stat[i * 13 + 2].value_length = 6;
    stat[i * 13 + 2].value = "Darren";
    expected[i * 13 + 2] = "OK";

    stat[i * 13 + 3].n_fileds = 2;
    stat[i * 13 + 3].cmd_length = 3;
    stat[i * 13 + 3].cmd = "GET",
    stat[i * 13 + 3].key_length = 7;
    stat[i * 13 + 3].key = "Teacher";
    stat[i * 13 + 3].value_length = 0;
    stat[i * 13 + 3].value = NULL;
    expected[i * 13 + 3] = "Darren";

    stat[i * 13 + 4].n_fileds = 2;
    stat[i * 13 + 4].cmd_length = 5;
    stat[i * 13 + 4].cmd = "EXIST",
    stat[i * 13 + 4].key_length = 7;
    stat[i * 13 + 4].key = "Teacher";
    stat[i * 13 + 4].value_length = 0;
    stat[i * 13 + 4].value = NULL;
    expected[i * 13 + 4] = "EXIST";

    stat[i * 13 + 5].n_fileds = 2;
    stat[i * 13 + 5].cmd_length = 3;
    stat[i * 13 + 5].cmd = "DEL",
    stat[i * 13 + 5].key_length = 7;
    stat[i * 13 + 5].key = "Teacher";
    stat[i * 13 + 5].value_length = 0;
    stat[i * 13 + 5].value = NULL;
    expected[i * 13 + 5] = "OK";

    stat[i * 13 + 6].n_fileds = 2;
    stat[i * 13 + 6].cmd_length = 3;
    stat[i * 13 + 6].cmd = "GET",
    stat[i * 13 + 6].key_length = 7;
    stat[i * 13 + 6].key = "Teacher";
    stat[i * 13 + 6].value_length = 0;
    stat[i * 13 + 6].value = NULL;
    expected[i * 13 + 6] = "NOT EXIST";

    stat[i * 13 + 7].n_fileds = 3;
    stat[i * 13 + 7].cmd_length = 3;
    stat[i * 13 + 7].cmd = "MOD",
    stat[i * 13 + 7].key_length = 7;
    stat[i * 13 + 7].key = "Teacher";
    stat[i * 13 + 7].value_length = 4;
    stat[i * 13 + 7].value = "King";
    expected[i * 13 + 7] = "NOT EXIST";

    stat[i * 13 + 8].n_fileds = 2;
    stat[i * 13 + 8].cmd_length = 5;
    stat[i * 13 + 8].cmd = "EXIST",
    stat[i * 13 + 8].key_length = 7;
    stat[i * 13 + 8].key = "Teacher";
    stat[i * 13 + 8].value_length = 0;
    stat[i * 13 + 8].value = NULL;
    expected[i * 13 + 8] = "NOT EXIST";

    stat[i * 13 + 9].n_fileds = 2;
    stat[i * 13 + 9].cmd_length = 3;
    stat[i * 13 + 9].cmd = "DEL";
    stat[i * 13 + 9].key_length = 7;
    stat[i * 13 + 9].key = "Teacher";
    stat[i * 13 + 9].value_length = 0;
    stat[i * 13 + 9].value = NULL;
    expected[i * 13 + 9] = "NOT EXIST";


    stat[i * 13 + 10].n_fileds = 3;
    stat[i * 13 + 10].cmd_length = 3;
    stat[i * 13 + 10].cmd = "SET",
    stat[i * 13 + 10].key_length = 7;
    stat[i * 13 + 10].key = "Teacher";
    stat[i * 13 + 10].value_length = 4;
    stat[i * 13 + 10].value = "King";
    expected[i * 13 + 10] = "OK";

    stat[i * 13 + 11].n_fileds = 3;
    stat[i * 13 + 11].cmd_length = 3;
    stat[i * 13 + 11].cmd = "SET",
    stat[i * 13 + 11].key_length = 7;
    stat[i * 13 + 11].key = "Teacher";
    stat[i * 13 + 11].value_length = 4;
    stat[i * 13 + 11].value = "King";
    expected[i * 13 + 11] = "EXIST";


    stat[i * 13 + 12].n_fileds = 2;
    stat[i * 13 + 12].cmd_length = 3;
    stat[i * 13 + 12].cmd = "DEL",
    stat[i * 13 + 12].key_length = 7;
    stat[i * 13 + 12].key = "Teacher";
    stat[i * 13 + 12].value_length = 0;
    stat[i * 13 + 12].value = NULL;
    expected[i * 13 + 12] = "OK";
    }
    kvs_msg_request_attach_statements(&request, stat, 13 * loop_count);
    test(server_fd, &request, expected, 13 * loop_count, "[array]: test multi statements");
    printf("%d bytes send in once.\n", request.msg_total_length);
    kvs_msg_request_destory(&request);
    return 0;
}

int test_multi_stat_hash(int server_fd, int loop_count){

    kvs_request_t request;
    kvs_msg_request_init(&request);
    kvs_statement_t *stat = kvs_msg_get_statements(13 * loop_count);
    char *expected[256];
    for (int i = 0; i < loop_count; i++){

    stat[i * 13 + 0].n_fileds = 3;
    stat[i * 13 + 0].cmd_length = 4;
    stat[i * 13 + 0].cmd = "HSET",
    stat[i * 13 + 0].key_length = 7;
    stat[i * 13 + 0].key = "Teacher";
    stat[i * 13 + 0].value_length = 4;
    stat[i * 13 + 0].value = "King";
    expected[i * 13 +0] = "OK";

    stat[i * 13 + 1].n_fileds = 2;
    stat[i * 13 + 1].cmd_length = 4;
    stat[i * 13 + 1].cmd = "HGET",
    stat[i * 13 + 1].key_length = 7;
    stat[i * 13 + 1].key = "Teacher";
    stat[i * 13 + 1].value_length = 0;
    stat[i * 13 + 1].value = NULL;
    expected[i * 13 +1] = "King";

    stat[i * 13 + 2].n_fileds = 3;
    stat[i * 13 + 2].cmd_length = 4;
    stat[i * 13 + 2].cmd = "HMOD",
    stat[i * 13 + 2].key_length = 7;
    stat[i * 13 + 2].key = "Teacher";
    stat[i * 13 + 2].value_length = 6;
    stat[i * 13 + 2].value = "Darren";
    expected[i * 13 +2] = "OK";

    stat[i * 13 + 3].n_fileds = 2;
    stat[i * 13 + 3].cmd_length = 4;
    stat[i * 13 + 3].cmd = "HGET",
    stat[i * 13 + 3].key_length = 7;
    stat[i * 13 + 3].key = "Teacher";
    stat[i * 13 + 3].value_length = 0;
    stat[i * 13 + 3].value = NULL;
    expected[i * 13 +3] = "Darren";

    stat[i * 13 + 4].n_fileds = 2;
    stat[i * 13 + 4].cmd_length = 6;
    stat[i * 13 + 4].cmd = "HEXIST",
    stat[i * 13 + 4].key_length = 7;
    stat[i * 13 + 4].key = "Teacher";
    stat[i * 13 + 4].value_length = 0;
    stat[i * 13 + 4].value = NULL;
    expected[i * 13 +4] = "EXIST";

    stat[i * 13 + 5].n_fileds = 2;
    stat[i * 13 + 5].cmd_length = 4;
    stat[i * 13 + 5].cmd = "HDEL",
    stat[i * 13 + 5].key_length = 7;
    stat[i * 13 + 5].key = "Teacher";
    stat[i * 13 + 5].value_length = 0;
    stat[i * 13 + 5].value = NULL;
    expected[i * 13 +5] = "OK";

    stat[i * 13 + 6].n_fileds = 2;
    stat[i * 13 + 6].cmd_length = 4;
    stat[i * 13 + 6].cmd = "HGET",
    stat[i * 13 + 6].key_length = 7;
    stat[i * 13 + 6].key = "Teacher";
    stat[i * 13 + 6].value_length = 0;
    stat[i * 13 + 6].value = NULL;
    expected[i * 13 +6] = "NOT EXIST";

    stat[i * 13 + 7].n_fileds = 3;
    stat[i * 13 + 7].cmd_length = 4;
    stat[i * 13 + 7].cmd = "HMOD",
    stat[i * 13 + 7].key_length = 7;
    stat[i * 13 + 7].key = "Teacher";
    stat[i * 13 + 7].value_length = 4;
    stat[i * 13 + 7].value = "King";
    expected[i * 13 +7] = "NOT EXIST";

    stat[i * 13 + 8].n_fileds = 2;
    stat[i * 13 + 8].cmd_length = 6;
    stat[i * 13 + 8].cmd = "HEXIST",
    stat[i * 13 + 8].key_length = 7;
    stat[i * 13 + 8].key = "Teacher";
    stat[i * 13 + 8].value_length = 0;
    stat[i * 13 + 8].value = NULL;
    expected[i * 13 +8] = "NOT EXIST";


    stat[i * 13 + 9].n_fileds = 2;
    stat[i * 13 + 9].cmd_length = 4;
    stat[i * 13 + 9].cmd = "HDEL";
    stat[i * 13 + 9].key_length = 7;
    stat[i * 13 + 9].key = "Teacher";
    stat[i * 13 + 9].value_length = 0;
    stat[i * 13 + 9].value = NULL;
    expected[i * 13 +9] = "NOT EXIST";


    stat[i * 13 + 10].n_fileds = 3;
    stat[i * 13 + 10].cmd_length = 4;
    stat[i * 13 + 10].cmd = "HSET",
    stat[i * 13 + 10].key_length = 7;
    stat[i * 13 + 10].key = "Teacher";
    stat[i * 13 + 10].value_length = 4;
    stat[i * 13 + 10].value = "King";
    expected[i * 13 +10] = "OK";

    stat[i * 13 + 11].n_fileds = 3;
    stat[i * 13 + 11].cmd_length = 4;
    stat[i * 13 + 11].cmd = "HSET",
    stat[i * 13 + 11].key_length = 7;
    stat[i * 13 + 11].key = "Teacher";
    stat[i * 13 + 11].value_length = 4;
    stat[i * 13 + 11].value = "King";
    expected[i * 13 +11] = "EXIST";


    stat[i * 13 + 12].n_fileds = 2;
    stat[i * 13 + 12].cmd_length = 4;
    stat[i * 13 + 12].cmd = "HDEL",
    stat[i * 13 + 12].key_length = 7;
    stat[i * 13 + 12].key = "Teacher";
    stat[i * 13 + 12].value_length = 0;
    stat[i * 13 + 12].value = NULL;
    expected[i * 13 +12] = "OK";

    }
    kvs_msg_request_attach_statements(&request, stat, 13 * loop_count);
    test(server_fd, &request, expected, 13 * loop_count, "[hash]: test multi statements");
    printf("%d bytes send in once.\n", request.msg_total_length);
    kvs_msg_request_destory(&request);
    return 0;

}

int test_multi_stat_rbtree(int server_fd, int loop_count){

    kvs_request_t request;
    kvs_msg_request_init(&request);
    kvs_statement_t *stat = kvs_msg_get_statements(13 * loop_count);
    char *expected[256];
    for (int i = 0; i < loop_count; i++){

    stat[i * 13 + 0].n_fileds = 3;
    stat[i * 13 + 0].cmd_length = 4;
    stat[i * 13 + 0].cmd = "RSET",
    stat[i * 13 + 0].key_length = 7;
    stat[i * 13 + 0].key = "Teacher";
    stat[i * 13 + 0].value_length = 4;
    stat[i * 13 + 0].value = "King";
    expected[i * 13 +0] = "OK";

    stat[i * 13 + 1].n_fileds = 2;
    stat[i * 13 + 1].cmd_length = 4;
    stat[i * 13 + 1].cmd = "RGET",
    stat[i * 13 + 1].key_length = 7;
    stat[i * 13 + 1].key = "Teacher";
    stat[i * 13 + 1].value_length = 0;
    stat[i * 13 + 1].value = NULL;
    expected[i * 13 +1] = "King";

    stat[i * 13 + 2].n_fileds = 3;
    stat[i * 13 + 2].cmd_length = 4;
    stat[i * 13 + 2].cmd = "RMOD",
    stat[i * 13 + 2].key_length = 7;
    stat[i * 13 + 2].key = "Teacher";
    stat[i * 13 + 2].value_length = 6;
    stat[i * 13 + 2].value = "Darren";
    expected[i * 13 +2] = "OK";

    stat[i * 13 + 3].n_fileds = 2;
    stat[i * 13 + 3].cmd_length = 4;
    stat[i * 13 + 3].cmd = "RGET",
    stat[i * 13 + 3].key_length = 7;
    stat[i * 13 + 3].key = "Teacher";
    stat[i * 13 + 3].value_length = 0;
    stat[i * 13 + 3].value = NULL;
    expected[i * 13 +3] = "Darren";

    stat[i * 13 + 4].n_fileds = 2;
    stat[i * 13 + 4].cmd_length = 6;
    stat[i * 13 + 4].cmd = "REXIST",
    stat[i * 13 + 4].key_length = 7;
    stat[i * 13 + 4].key = "Teacher";
    stat[i * 13 + 4].value_length = 0;
    stat[i * 13 + 4].value = NULL;
    expected[i * 13 +4] = "EXIST";

    stat[i * 13 + 5].n_fileds = 2;
    stat[i * 13 + 5].cmd_length = 4;
    stat[i * 13 + 5].cmd = "RDEL",
    stat[i * 13 + 5].key_length = 7;
    stat[i * 13 + 5].key = "Teacher";
    stat[i * 13 + 5].value_length = 0;
    stat[i * 13 + 5].value = NULL;
    expected[i * 13 +5] = "OK";

    stat[i * 13 + 6].n_fileds = 2;
    stat[i * 13 + 6].cmd_length = 4;
    stat[i * 13 + 6].cmd = "RGET",
    stat[i * 13 + 6].key_length = 7;
    stat[i * 13 + 6].key = "Teacher";
    stat[i * 13 + 6].value_length = 0;
    stat[i * 13 + 6].value = NULL;
    expected[i * 13 +6] = "NOT EXIST";

    stat[i * 13 + 7].n_fileds = 3;
    stat[i * 13 + 7].cmd_length = 4;
    stat[i * 13 + 7].cmd = "RMOD",
    stat[i * 13 + 7].key_length = 7;
    stat[i * 13 + 7].key = "Teacher";
    stat[i * 13 + 7].value_length = 4;
    stat[i * 13 + 7].value = "King";
    expected[i * 13 +7] = "NOT EXIST";

    stat[i * 13 + 8].n_fileds = 2;
    stat[i * 13 + 8].cmd_length = 6;
    stat[i * 13 + 8].cmd = "REXIST",
    stat[i * 13 + 8].key_length = 7;
    stat[i * 13 + 8].key = "Teacher";
    stat[i * 13 + 8].value_length = 0;
    stat[i * 13 + 8].value = NULL;
    expected[i * 13 +8] = "NOT EXIST";



    stat[i * 13 + 9].n_fileds = 2;
    stat[i * 13 + 9].cmd_length = 4;
    stat[i * 13 + 9].cmd = "RDEL";
    stat[i * 13 + 9].key_length = 7;
    stat[i * 13 + 9].key = "Teacher";
    stat[i * 13 + 9].value_length = 0;
    stat[i * 13 + 9].value = NULL;
    expected[i * 13 +9] = "NOT EXIST";


    stat[i * 13 + 10].n_fileds = 3;
    stat[i * 13 + 10].cmd_length = 4;
    stat[i * 13 + 10].cmd = "RSET",
    stat[i * 13 + 10].key_length = 7;
    stat[i * 13 + 10].key = "Teacher";
    stat[i * 13 + 10].value_length = 4;
    stat[i * 13 + 10].value = "King";
    expected[i * 13 +10] = "OK";

    stat[i * 13 + 11].n_fileds = 3;
    stat[i * 13 + 11].cmd_length = 4;
    stat[i * 13 + 11].cmd = "RSET",
    stat[i * 13 + 11].key_length = 7;
    stat[i * 13 + 11].key = "Teacher";
    stat[i * 13 + 11].value_length = 4;
    stat[i * 13 + 11].value = "King";
    expected[i * 13 +11] = "EXIST";


    stat[i * 13 + 12].n_fileds = 2;
    stat[i * 13 + 12].cmd_length = 4;
    stat[i * 13 + 12].cmd = "RDEL",
    stat[i * 13 + 12].key_length = 7;
    stat[i * 13 + 12].key = "Teacher";
    stat[i * 13 + 12].value_length = 0;
    stat[i * 13 + 12].value = NULL;
    expected[i * 13 +12] = "OK";


    }
    kvs_msg_request_attach_statements(&request, stat, 13 * loop_count);
    test(server_fd, &request, expected, 13 * loop_count, "[rbtree]: test multi statements");
    printf("%d bytes send in once.\n", request.msg_total_length);
    kvs_msg_request_destory(&request);
    return 0;

}

int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);
    int loop_count = 8;
    test_multi_stat_array(serverfd, loop_count);
    test_multi_stat_hash(serverfd, loop_count);
    test_multi_stat_rbtree(serverfd, loop_count);

    close(serverfd);
    return 0;
}