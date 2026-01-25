#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "testlib.h"
#include "hiredis/hiredis.h"


int main(){
    redisContext *c = NULL;
    c = redisConnect(ip, port);

    int loop_count = 1000;

    time_used = 0;
    for(int i = 0; i < loop_count; i ++){
        test_fundmental_resp_array_no_print(c);
    }
    long time_used_array = time_used;

    time_used = 0;
    for(int i = 0; i < loop_count; i ++){
        test_fundmental_resp_hash_no_print(c);
    }
    long time_used_hash = time_used;

    time_used = 0;
    for(int i = 0; i < loop_count; i ++){
        test_fundmental_resp_rbtree_no_print(c);
    }
    long time_used_rbtree = time_used;

    printf("[array]: qps = %f\n", 11 * loop_count * 1e6/time_used_array);
    printf("[hash]: qps = %f\n", 11 * loop_count * 1e6/time_used_hash);
    printf("[rbtree]: qps = %f\n", 11 * loop_count * 1e6/time_used_rbtree);

    redisFree(c);
    return 0;
}