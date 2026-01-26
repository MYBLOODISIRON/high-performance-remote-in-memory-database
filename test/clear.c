#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <hiredis/hiredis.h>

#include "testlib.h"

int main(){
    redisContext *c = NULL;
    c = redisConnect(ip, port);

    int loop_count = 1000;
    char command[1024];
    for(int idx = 0; idx < loop_count; idx++){
        sprintf(command, "DEL KEY%d", idx);
        freeReplyObject(redisCommand(c, command));
        sprintf(command, "HDEL KEY%d", idx);
        freeReplyObject(redisCommand(c, command));
        sprintf(command, "RDEL KEY%d", idx);
        freeReplyObject(redisCommand(c, command));
    }

    redisFree(c);
    return 0;
}