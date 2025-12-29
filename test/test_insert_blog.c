#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testlib.h"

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

int test_insert_blog(int serverfd, char *blog_path){
    char *title_buffer = (char*)malloc(64);
    char *body_buffer = (char*)malloc(4096);


    read_blog(blog_path, title_buffer, 64, body_buffer, 4096);
    int blog_title_length = strlen(title_buffer);
    int blog_body_length = strlen(body_buffer);

    kvs_request_t request;
    kvs_msg_request_init(&request);
    kvs_statement_t *stat = kvs_msg_get_statements(1);
    stat->n_fileds = 3;
    stat->cmd_length = 3;
    stat->cmd = "SET";
    stat->key_length = blog_title_length;
    stat->key = title_buffer;
    stat->value_length = blog_body_length;
    stat->value = body_buffer;
    kvs_msg_request_attach_statements(&request, stat, 1);
    char *resp = "OK";
    test(serverfd, &request, &resp, 1, "[array]: insert blog");
    kvs_msg_request_destory(&request);

    kvs_msg_request_init(&request);
    stat = kvs_msg_get_statements(1);
    stat->n_fileds = 3;
    stat->cmd_length = 4;
    stat->cmd = "HSET";
    stat->key_length = blog_title_length;
    stat->key = title_buffer;
    stat->value_length = blog_body_length;
    stat->value = body_buffer;
    kvs_msg_request_attach_statements(&request, stat, 1);
    test(serverfd, &request, &resp, 1, "[hash]: insert blog");
    kvs_msg_request_destory(&request);

    kvs_msg_request_init(&request);
    stat = kvs_msg_get_statements(1);
    stat->n_fileds = 3;
    stat->cmd_length = 4;
    stat->cmd = "RSET";
    stat->key_length = blog_title_length;
    stat->key = title_buffer;
    stat->value_length = blog_body_length;
    stat->value = body_buffer;
    kvs_msg_request_attach_statements(&request, stat, 1);
    test(serverfd, &request, &resp, 1, "[rbtree]: insert blog");
    kvs_msg_request_destory(&request);



    free(title_buffer);
    free(body_buffer);
    return 0;
}


int main(int argc, char *argv[]){
    if(argc < 2){
        printf("blog file path is needed.\n");
        return -1;
    }
    char *blog_path = argv[1];
    int serverfd = connect_to_server(ip, port);
    test_insert_blog(serverfd, blog_path);
    return 0;
}