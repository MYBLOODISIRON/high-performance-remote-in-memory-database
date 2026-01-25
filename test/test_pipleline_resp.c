#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <hiredis/hiredis.h>

#include "testlib.h"

int main(int argc, char *argv[]){
    redisContext *c = NULL;
    redisReply *reply = NULL;
    c = redisConnect(ip, port);

    int loop_count = 1000;

    char command [1024];
    for(int idx = 0; idx < loop_count; idx++){
        sprintf(command, "SET KEY%d VALUE%d", idx, idx);
        redisAppendCommand(c, command);
    }
    for(int idx = 0; idx < loop_count; idx ++){
        redisGetReply(c, (void*)&reply);
        printf("[array]reply is: %s\n", reply->str);
        freeReplyObject(reply);
    }


    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(command, "HSET KEY%d VALUE%d", idx, idx);
        redisAppendCommand(c, command);
    }
    for(int idx = 0; idx < loop_count; idx ++){
        redisGetReply(c, (void *)&reply);
        printf("[hash]reply is: %s\n", reply->str);
        freeReplyObject(reply);
    }

    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(command, "RSET KEY%d VALUE%d", idx, idx);
        redisAppendCommand(c, command);
    }
    for(int idx = 0; idx < loop_count; idx ++){
        redisGetReply(c, (void*)&reply);
        printf("[rbtree]reply is: %s\n", reply->str);
        freeReplyObject(reply);
    }


    redisFree(c);
    return 0;
}