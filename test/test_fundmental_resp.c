#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <hiredis/hiredis.h>

#include "testlib.h"


int main(){

    redisContext *c = NULL;
    redisReply *reply = NULL;
    c = redisConnect(ip, port);
    
    test_fundmental_resp_array(c);
    test_fundmental_resp_hash(c);
    test_fundmental_resp_rbtree(c);

    redisFree(c);
    return 0;
}