#ifndef __MEMORY_POOL_H_
#define __MEMORY_POOL_H_

#include <stdio.h>

#define MP_SYSTEM 0
#define MP_JEMALLOC 1
#define MP_MY_MP 2

#define MP MP_MY_MP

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
extern int mp_init(mp_t *pool);
extern int mp_destory(mp_t *pool);
extern void* mp_malloc(mp_t *pool, size_t size);
extern int mp_free(mp_t *pool, void* mem);

extern mp_t global_mp;

#endif