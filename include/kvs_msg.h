#ifndef __KVS_MSG_H__
#define __KVS_MSG_H_

typedef struct kvs_statement_s{
    unsigned char   n_fileds;
    unsigned int    cmd_length;
    char            *cmd;
    unsigned int    key_length;
    char            *key;
    unsigned int    value_length;
    char            *value;
}kvs_statement_t;

typedef struct kvs_msg_s{
    unsigned int        msg_total_length;
    unsigned int        n_statements;
    kvs_statement_t     *statements;
}kvs_msg_t;

int kvs_msg_init                (kvs_msg_t *msg);
int kvs_msg_destory             (kvs_msg_t *msg);
int kvs_msg_attach_statements   (kvs_msg_t *msg, unsigned int n_statements, char *statements);
int kvs_msg_set_meta            (kvs_msg_t *msg, unsigned int msg_total_length, unsigned int n_statements);

#endif