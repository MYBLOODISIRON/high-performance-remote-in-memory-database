#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define MP_PAGE_SIZE 4096
#define MP_BLOCK_SIZE 128

#include "memory_pool.h"

mp_t global_mp;

mp_page_t *mp_get_new_page(void){
    void *mem = malloc(MP_PAGE_SIZE);
    if(mem == NULL)
        return NULL;
    mp_page_t *page = (mp_page_t*)mem;
    page->next = NULL;

    int n = sizeof(mp_page_t) / MP_BLOCK_SIZE;
    if((sizeof(mp_page_t) % MP_BLOCK_SIZE) != 0)
        n += 1;
    
    char *list_node = (char*)mem + n * MP_BLOCK_SIZE;
    page->free_list_head = page->start = list_node;
    char *edge = page->edge = (char*)mem + MP_PAGE_SIZE;
    char *next = list_node + MP_BLOCK_SIZE;
    while(next < edge){
        *(char**)list_node = next;
        list_node = next;
        next += MP_BLOCK_SIZE;
    }
    *(char**)list_node = NULL;
    return page;
}

void *mp_get_block(mp_page_t *page){
    if(page == NULL)return NULL;
    if(page->free_list_head != NULL){
        void* block = page->free_list_head;
        page->free_list_head = *(char**)block;
        return block;
    }
    return NULL;
}

int mp_restore_block(mp_page_t *page, void *block){
    if(page == NULL)return -1;
    if((char*)block < page->start || (char*)block >= page->edge)return -1;
    *(char**)block = page->free_list_head;
    page->free_list_head = (char*)block;
    return 0;
}



#define TEST_1 0
#if TEST_1
int main(){
    mp_page_t *page = mp_get_new_page();
    char *block = mp_get_block(page);
    char *block1 = mp_get_block(page);
    char *block2 = mp_get_block(page);
    printf("%p\n", block);
    printf("%p\n", block1);
    printf("%p\n", block2);
    mp_free_block(page, block);
    block = mp_get_block(page);
    printf("%p\n", block);
    return 0;
}
#endif



void* mp_alloc_block(mp_t *pool){
    if(pool == NULL){
        return NULL;
    }
    mp_page_t *page = pool->pages;
    while(page != NULL){
        void *block = mp_get_block(page);
        if(block != NULL) return block;
        else page = page->next;
    }
    page = mp_get_new_page();
    if(page == NULL) return NULL;
    page->next = pool->pages;
    pool->pages = page;
    return mp_get_block(page);
}

int mp_free_block(mp_t *pool, void *block){
    if(pool == NULL) return -1;
    mp_page_t *page = pool->pages;
    while(page != NULL){
        if((char*)block >= page->start && (char*)block < page->edge){
            mp_restore_block(page, block);
            return 0;
        }
        page = page->next;
    }
    return -1;
}

void* mp_alloc_huge(mp_t *pool, size_t size){
    if(pool == NULL || size <= 0) return NULL;
    void *mem = malloc(size);
    if(mem != NULL){
        mp_huge_t *huge = mp_alloc_block(pool);
        if(huge != NULL){
            huge->mem = mem;
            huge->next = pool->huges;
            pool->huges = huge;
            return mem;
        }
        free(mem);
    }
    return NULL;
}

int mp_free_huge(mp_t *pool, void* mem){
    if(pool == NULL || mem == NULL) return -1;
    mp_huge_t *huge = pool->huges;
    mp_huge_t *pre = NULL;
    while(huge != NULL){
        if(huge->mem == (char*)mem){
            free(mem);
            if(pre != NULL){
                pre->next = huge->next;
            }
            else{
                pool->huges = huge->next;
            }
            mp_free_block(pool, huge);
            return 0;
        }
        pre = huge;
        huge = huge->next;
    }
    return -1;
}

int mp_init(mp_t *pool){
    if(pool == NULL)return -1;
    pool->huges = NULL;
    pool->pages = mp_get_new_page();
    return 0;
}

int mp_destory(mp_t *pool){
    if(pool == NULL)return -1;
    mp_huge_t *huge = pool->huges;
    while(huge != NULL){
        free(huge->mem);
        huge = huge->next;
    }

    mp_page_t *page = pool->pages;
    mp_page_t *next_page = NULL;
    while(page != NULL){
        next_page = page->next;
        free(page);
        page = next_page;
    }
    pool->huges = NULL;
    pool->pages = NULL;
    return 0;
}

void* mp_malloc(mp_t *pool, size_t size){
    if(pool == NULL || size <= 0)return NULL;
    if(size <= MP_BLOCK_SIZE){
        return mp_alloc_block(pool);
    }
    else{
        return mp_alloc_huge(pool, size);
    }
};

int mp_free(mp_t *pool, void* mem){
    if(pool == NULL || mem == NULL) return -1;
    int ret = mp_free_block(pool, mem);
    if(ret != 0){
        ret = mp_free_huge(pool, mem);
    }
    return ret;
}

