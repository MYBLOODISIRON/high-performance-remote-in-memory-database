#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>

#include "memory_pool.h"
#include "kvs_list.h"

int kvs_list_init(kvs_list_t *list){
    if(list == NULL) return -1;
    memset(list, 0, sizeof(kvs_list_t));
    return 0;
}


int kvs_list_destory(kvs_list_t *list){
    if(list == NULL) return -1;
    kvs_list_node_t *cur = list->list_head;
    kvs_list_node_t *next = NULL;
    while(cur != NULL){
        next = cur->next;
        kvs_free(cur);
        cur = next;
    }
    list->node_count = 0;
    return 0;
}


kvs_list_node_t* kvs_list_create_node(void *node_data){
    kvs_list_node_t *new_node = (kvs_list_node_t*) kvs_malloc(sizeof(struct kvs_list_node_s));
    if(new_node != NULL){
        new_node->next = NULL;
        new_node->data = node_data;
        return new_node;
    }
    return NULL;
}

int kvs_list_insert(kvs_list_t *list, kvs_list_node_t *node){
    if(list == NULL || node == NULL) return -1;
    node->next = list->list_head;
    list->list_head = node;
    list->node_count ++;
    return 0;
}



int kvs_list_traverse(kvs_list_t *list, kvs_list_node_handler handler){
    if(list == NULL || handler == NULL) return -1;
    kvs_list_node_t *cur = list->list_head;
    while(cur != NULL){
        handler(cur);
        cur = cur->next;
    }
    return 0;
}

int kvs_list_traverse_with_arg(kvs_list_t *list, kvs_list_node_handler_with_arg handler, ...){
    if(list == NULL || handler == NULL) return -1;
    kvs_list_node_t *cur = list->list_head;
    va_list args;
    va_start(args, handler);
    while(cur != NULL){
        handler(cur, args);
        cur = cur->next;
    }
    va_end(args);
    return 0;
}


int kvs_list_clear(kvs_list_t *list){
    if(list == NULL) return -1;
    list->node_count = 0;
    kvs_list_node_t *cur = list->list_head;
    kvs_list_node_t *next = NULL;
    while(cur != NULL){
        next = cur->next;
        kvs_free(cur);
        cur = next;
    }
    list->list_head = NULL;
    return 0;
}