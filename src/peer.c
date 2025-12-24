#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#include<unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include "peer.h"
#include "kvs_connection.h"
#include "memory_pool.h"
#include "kvs_protocol.h"

int peer_flag = 0; // 0 is master, 1 is servant;
int peers[MAX_PEER];
char *master_address;
unsigned short master_port;
unsigned int peer_count = 0;

int connect_master(char *address, unsigned short port){
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if(fd < 0){
        perror("connect_master: create fd failed.\n");
        exit(-1);
    }
    struct sockaddr_in master_addr;
    memset(&master_addr, 0, sizeof(struct sockaddr_in));
    master_addr.sin_family = AF_INET;
    master_addr.sin_addr.s_addr = inet_addr(address);
    master_addr.sin_port = htons(port);
    if(connect(fd, (struct sockaddr*)&master_addr, (socklen_t)sizeof(struct sockaddr_in)) != 0){
        perror("connect_master: connect to master failed.\n");
        close(fd);
        exit(-1);
    }

    return fd;
}

int init_peers(void){
    memset(peers, 0, MAX_PEER * 4);
    return 0;
}


// return value: 1 fd is peer, 0 is not peer;
int is_peer(int fd){
    if(fd < 0){
        printf("is_peer: invalid fd.\n");
        exit(-1);
    }
    return kvs_get_connection(fd)->is_peer;
}

int set_peer(int fd){
    if(fd < 0){
        printf("set_peer: invalid fd.\n");
        exit(-1);
    }
    for(int idx = 0; idx < MAX_PEER; idx ++){
        if(peers[idx] == 0){
            peers[idx] = fd;
            kvs_get_connection(fd)->is_peer = 1;
            peer_count++;
            return 0;
        }
    }

    return -1;
}

int unset_peer(int fd){
    if(fd < 0){
        printf("unset_peer: invalid fd.\n");
        exit(-1);
    }

    for(int idx = 0; idx < MAX_PEER; idx ++){
        if(peers[idx] == fd){
            peers[idx] = 0;
            kvs_get_connection(fd)->is_peer = 0;
            peer_count--;
            return 0;
        }
    }
    
    return -1;
}

int sync_to_other_peer(char *cmd, char *key, char *value, int fd){
    if(peer_count == 0)return 0;
    if(cmd == NULL)
    {
        printf("sync_to_other_peer: invalid cmd or key.\n");
        return -1;
    }
    if(fd < 0){
        printf("sync_to_other_peer: invalid fd.\n");
        return -1;
    }
    if(key == NULL)key = "";
    if(value == NULL)value = "";
    int msg_length = strlen(cmd) + strlen(key) + strlen(value) + 3;
    char *msg = (char *)kvs_malloc(msg_length);
    sprintf(msg, "%s %s %s", cmd, key, value);

    int peerfd;
    kvs_connection_t *conn = NULL;
    char *not_send_msg = NULL;
    for(int idx = 0; idx < MAX_PEER; idx ++){
        peerfd = peers[idx];
        if(peerfd != 0 && peerfd != fd){
            conn = kvs_get_connection(peerfd);
            if(conn -> send_msg_length != 0){
                not_send_msg = (char *)kvs_malloc(conn -> send_msg_length);
                memcpy(not_send_msg, conn -> send_buffer, conn -> send_msg_length);
                msg_length = conn -> send_msg_length + msg_length + strlen(KVS_PROT_RESPS_SAPARATOR) -1;
                kvs_connection_set_sbuffer(conn, msg_length);
                sprintf(conn -> send_buffer, "%s"KVS_PROT_RESPS_SAPARATOR"%s", not_send_msg, msg);
                kvs_free(not_send_msg);
            }
            else{
                kvs_connection_set_sbuffer(conn, msg_length);
                memcpy(conn -> send_buffer, msg, msg_length);
            }
            conn -> send_msg_length = msg_length;
        }
    }
    kvs_free(msg);
    return 0;
}