#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "testlib.h"


int main(int argc, char *argv[]){
    if(argc < 2){
        printf("blog title is need.\n");
        return -1;
    }
    int serverfd = connect_to_server(ip, port);
    char *blog_title = argv[1];
    int title_length = strlen(blog_title);

    kvs_request_t request;
    kvs_msg_request_init(&request);
    kvs_statement_t *stat = kvs_msg_get_statements(1);

    stat[0].n_fileds = 2;
    stat[0].cmd = "GET";
    stat[0].cmd_length = 3;
    stat[0].key = blog_title;
    stat[0].key_length = title_length;
    stat[0].value = NULL;
    stat[0].value_length = 0;


    kvs_msg_request_attach_statements(&request, stat, 1);
    send_request(serverfd, &request);
    kvs_msg_request_destory(&request);

    kvs_responses_t responses;
    kvs_msg_responses_init(&responses);
    recv_response(serverfd, &responses);

    kvs_response_t *resp_data = responses.resps;
    
    printf("[array]:the blog's body is followed,\n%s\n", resp_data[0].resp);
    kvs_msg_responses_destory(&responses);


    kvs_msg_request_init(&request);
    stat = kvs_msg_get_statements(1);

    stat[0].n_fileds = 2;
    stat[0].cmd = "HGET";
    stat[0].cmd_length = 4;
    stat[0].key = blog_title;
    stat[0].key_length = title_length;
    stat[0].value = NULL;
    stat[0].value_length = 0;

    kvs_msg_request_attach_statements(&request, stat, 1);
    send_request(serverfd, &request);
    kvs_msg_request_destory(&request);


    kvs_msg_responses_init(&responses);
    recv_response(serverfd, &responses);

    resp_data = responses.resps;

    printf("[hash]:the blog's body is followed,\n%s\n", resp_data[0].resp);
    kvs_msg_responses_destory(&responses);


    kvs_msg_request_init(&request);
    stat = kvs_msg_get_statements(1);

    stat[0].n_fileds = 2;
    stat[0].cmd = "RGET";
    stat[0].cmd_length = 4;
    stat[0].key = blog_title;
    stat[0].key_length = title_length;
    stat[0].value = NULL;
    stat[0].value_length = 0;

    kvs_msg_request_attach_statements(&request, stat, 1);
    send_request(serverfd, &request);
    kvs_msg_request_destory(&request);


    kvs_msg_responses_init(&responses);
    recv_response(serverfd, &responses);

    resp_data = responses.resps;

    printf("[rbtree]:the blog's body is followed,\n%s\n", resp_data[0].resp);
    kvs_msg_responses_destory(&responses);

    close(serverfd);
    return 0;
}