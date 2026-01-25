#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <hiredis/hiredis.h>

#include "testlib.h"

int main(){
    redisContext *c = NULL;
    redisReply *reply = NULL;
    c = redisConnect(ip, port);
    int loop_count = 1000;

    char command[1024];
    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(command, "SET KEY%d VALUE%d", idx, idx);
        reply = redisCommand(c, command);
        printf("[array]reply is %s\n", reply->str);
        freeReplyObject(reply);
        reply = NULL;
    }

    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(command, "HSET KEY%d VALUE%d", idx, idx);
        reply = redisCommand(c, command);
        printf("[hash]reply is %s\n", reply->str);
        freeReplyObject(reply);
        reply = NULL;
    }

    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(command, "RSET KEY%d VALUE%d", idx, idx);
        reply = redisCommand(c, command);
        printf("[rbtree]reply is %s\n", reply->str);
        freeReplyObject(reply);
        reply = NULL;
    }
    reply = redisCommand(c, "SAVE");
    if(0 == strcmp(reply->str, "OK")){
        printf("save success\n");
    }
    else{
        printf("save failed\n");
    }
    freeReplyObject(reply);


    redisFree(c);
    return 0;
}