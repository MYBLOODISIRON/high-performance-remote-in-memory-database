#ifndef __MEMORY_POOL_H__
#define __MEMORY_POOL_H__

#include <stdio.h>

#define MP_SYSTEM   0
#define MP_JEMALLOC 1
#define MP_MY_MP    2

#define MP  MP_MY_MP

#if MP == MP_MY_MP

#define MP_PAGE_SIZE    4096
#define MP_BLOCK_SIZE   128

typedef struct mp_page_s{
    char *start, *edge;
    char* free_list_head;
    struct mp_page_s *next;
}mp_page_t;

typedef struct mp_huge_s{
    char *mem;
    struct mp_huge_s *next;
}mp_huge_t;

typedef struct mp_s{
    mp_page_t *pages;
    mp_huge_t *huges;
}mp_t;


#endif

extern int kvs_mp_init(void);
extern int kvs_mp_destory(void);
extern void* kvs_malloc(size_t size);
extern int kvs_free(void *ptr);

#endif