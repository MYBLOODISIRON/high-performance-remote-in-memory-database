#ifndef __KVS_CONFIG_H__
#define __KVS_CONFIG_H__



typedef struct kvs_config_s{
    unsigned short  host_port;
    unsigned char   enable_log;
    unsigned char   enable_peer;
    unsigned char   is_master;
    char            master_ip[16];
    unsigned short  master_port;
}kvs_config_t;

extern kvs_config_t global_config;
int kvs_config_load_config(char *path);
#endif