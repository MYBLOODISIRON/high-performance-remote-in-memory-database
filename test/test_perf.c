#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>
#include "testlib.h"

#define TIME_SUB_MS(tv1, tv2)  ((tv1.tv_sec - tv2.tv_sec) * 1000 + (tv1.tv_usec - tv2.tv_usec) / 1000)

int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);
    int loop_count = 100;
    struct timeval tv_begin, tv_end;



    printf("[array]:\n");
    gettimeofday(&tv_begin, NULL);
    for(int i = 0; i < loop_count; i++){
        test_fundmental_array(serverfd);
    }
    gettimeofday(&tv_end, NULL);
    printf("\n");
    int time_used_array = TIME_SUB_MS(tv_end, tv_begin);
    



    printf("[hash]:\n");
    gettimeofday(&tv_begin, NULL);
    for(int i = 0; i < loop_count; i++){
        test_fundmental_hash(serverfd);
    }
    gettimeofday(&tv_end, NULL);
    printf("\n");
    int time_used_hash = TIME_SUB_MS(tv_end, tv_begin);  




    printf("[rbtree]:\n");
    gettimeofday(&tv_begin, NULL);
    for(int i = 0; i < loop_count; i++){
        test_fundmental_rbtree(serverfd);
    }
    gettimeofday(&tv_end, NULL);
    printf("\n");
    int time_used_rbtree = TIME_SUB_MS(tv_end, tv_begin);



    printf("\n");

    printf("[array]:qps = %f\n", 9.0*loop_count*1000/time_used_array);
    printf("[hash]:qps = %f\n", 9.0*loop_count*1000/time_used_hash);
    printf("[rbtree]:qps = %f\n", 9.0*loop_count*1000/time_used_rbtree);

    close(serverfd);
    return 0;
}