#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "testlib.h"


int main(int argc, char *argv[]){
    int serverfd = connect_to_server(ip, port);

    printf("[array]:\n");
    test(serverfd, "SET ME WAW@@GET ME@@EXIST ME@@MOD ME killy@@GET ME@@DEL ME@@GET ME@@EXIST ME", "OK\r\nWAW\r\nEXIST\r\nOK\r\nkilly\r\nOK\r\nNOT EXIST\r\nNOT EXIST\r\n", "multi-statement: SET/GET/EXIST/MOD/GET/DEL/GET/EXIST");
    printf("\n");

    printf("[hash]:\n");
    test(serverfd, "HSET ME WAW@@HGET ME@@HEXIST ME@@HMOD ME killy@@HGET ME@@HDEL ME@@HGET ME@@HEXIST ME", "OK\r\nWAW\r\nEXIST\r\nOK\r\nkilly\r\nOK\r\nNOT EXIST\r\nNOT EXIST\r\n", "multi-statement: HSET/HGET/HEXIST/HMOD/HGET/HDEL/HGE/HEXIST");
    printf("\n");

    printf("[rbtree]:\n");
    test(serverfd, "RSET ME WAW@@RGET ME@@REXIST ME@@RMOD ME killy@@RGET ME@@RDEL ME@@RGET ME@@REXIST ME", "OK\r\nWAW\r\nEXIST\r\nOK\r\nkilly\r\nOK\r\nNOT EXIST\r\nNOT EXIST\r\n", "multi-statement: RSET/RGET/REXIST/RMOD/RGET/RDEL/RGET/REXIST");
    printf("\n");
    
    return 0;
}