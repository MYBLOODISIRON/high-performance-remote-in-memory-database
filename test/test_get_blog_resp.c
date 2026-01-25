#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <hiredis/hiredis.h>

#include "testlib.h"


int main(int argc, char *argv[]){

    if(argc < 2){
        printf("blog title is need.\n");
        return -1;
    }
    char *blog_title = argv[1];
    redisContext *c = NULL;
    redisReply *reply = NULL;
    c = redisConnect(ip, port);

    reply = redisCommand(c, "GET %s", blog_title);
    printf("\n-- [array]: blog body is followed,\n%s", reply->str);
    freeReplyObject(reply);

    reply = redisCommand(c, "HGET %s", blog_title);
    printf("\n-- [hash]: blog body is followed,\n%s", reply->str);
    freeReplyObject(reply);

    reply = redisCommand(c, "RGET %s", blog_title);
    printf("\n-- [rbtree]: blog body is followed,\n%s", reply->str);
    freeReplyObject(reply);


    redisFree(c);
    return 0;
}