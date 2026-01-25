#ifndef __KVS_LIST_H__
#define __KVS_LIST_H__
#include <stdarg.h>

typedef struct kvs_list_node_s{
    struct kvs_list_node_s  *next;
    void                    *data;
}kvs_list_node_t;

typedef struct kvs_list_s{
    kvs_list_node_t *list_head;
    unsigned int    node_count;
}kvs_list_t;

typedef void    (*kvs_list_node_handler)   (kvs_list_node_t*);
typedef void    (*kvs_list_node_handler_with_arg)   (kvs_list_node_t*, void *);

int                 kvs_list_init       (kvs_list_t* list);
int                 kvs_list_destory    (kvs_list_t *list);
kvs_list_node_t*    kvs_list_create_node(void *node_data);
int                 kvs_list_insert     (kvs_list_t *list, kvs_list_node_t *node);
int                 kvs_list_traverse   (kvs_list_t *list, kvs_list_node_handler handler);
int                 kvs_list_traverse_with_arg  (kvs_list_t *list, kvs_list_node_handler_with_arg handler, void *args);
int                 kvs_list_clear      (kvs_list_t *list);
#endif