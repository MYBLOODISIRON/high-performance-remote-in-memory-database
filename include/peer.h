#ifndef __PEER_H__
#define __PEER_H__

#define MAX_PEER 32

extern int peer_flag;
extern char *master_address;
extern unsigned short master_port;

extern int connect_master(char *address, unsigned short port);
extern int is_peer(int fd);
extern int set_peer(int fd);
extern int unset_peer(int fd);
extern int init_peers(void);
extern int sync_to_other_peer(char *cmd, char* key, char *value, int fd);

#endif