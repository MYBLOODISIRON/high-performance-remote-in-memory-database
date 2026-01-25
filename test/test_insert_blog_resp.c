#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <hiredis/hiredis.h>
#include "testlib.h"


extern int read_blog(char *blog_path, char *title, int title_blength, char *body, int body_blength);
int main(int argc, char *argv[]){

    if(argc < 2){
        printf("blog file path is needed.\n");
        return -1;
    }

    redisContext *c = NULL;
    c = redisConnect(ip, port);
    redisReply *reply = NULL;

    char blog_title [1024];
    char blog_body [4096];

    read_blog(argv[1], blog_title, 1024, blog_body, 1024);

    reply = redisCommand(c, "SET %s %s", blog_title, blog_body);
    if(0 == strcmp(reply->str, "OK")){
        printf("[array]: insert blog.\n");
    }
    freeReplyObject(reply);

    reply = redisCommand(c, "HSET %s %s", blog_title, blog_body);
    if(0 == strcmp(reply->str, "OK")){
        printf("[hash]: insert blog.\n");
    }
    freeReplyObject(reply);

    reply = redisCommand(c, "RSET %s %s", blog_title, blog_body);
    if(0 == strcmp(reply->str, "OK")){
        printf("[rbtree]: insert blog.\n");
    }
    freeReplyObject(reply);



    redisFree(c);
    return 0;
}