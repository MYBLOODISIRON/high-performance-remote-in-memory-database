#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <hiredis/hiredis.h>

#include "testlib.h"

int main(){
    redisContext *c = NULL;
    redisReply *reply = NULL;
    c = redisConnect(ip, port);

    int loop_count = 1000;
    char expected_reply [1024];
    char command [1024];

    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(expected_reply, "VALUE%d", idx);
        sprintf(command, "GET KEY%d", idx);
        reply = redisCommand(c, command);
        if(0 == strcmp(reply->str, expected_reply)){
            printf("[array]correct reply\n");
        }
        else{
            printf("[array]incorrect reply: idx = %d\n", idx);
        }
        freeReplyObject(reply);
        reply = NULL;
    }


    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(expected_reply, "VALUE%d", idx);
        sprintf(command, "HGET KEY%d", idx);
        reply = redisCommand(c, command);
        if(0 == strcmp(reply->str, expected_reply)){
            printf("[hash]correct reply\n");
        }
        else{
            printf("[hash]incorrect reply: idx = %d\n", idx);
        }
        freeReplyObject(reply);
        reply = NULL;
    }

    for(int idx = 0; idx < loop_count; idx ++){
        sprintf(expected_reply, "VALUE%d", idx);
        sprintf(command, "RGET KEY%d", idx);
        reply = redisCommand(c, command);
        if(0 == strcmp(reply->str, expected_reply)){
            printf("[rbtree]correct reply\n");
        }
        else{
            printf("[rbtree]incorrect reply: idx = %d\n", idx);
        }
        freeReplyObject(reply);
        reply = NULL;
    }


    redisFree(c);
    return 0;
}