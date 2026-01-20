#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#include "kvs_ring_buffer.h"
#include "memory_pool.h"

int kvs_ring_buffer_init(kvs_ring_buffer_t *ring, unsigned int length){
    if(ring == NULL || length == 0) return -1;
    char *buffer = kvs_malloc(length);
    if(buffer == NULL) return -2;
    ring->buffer = buffer;
    ring->buffer_length = length;
    ring->free_length = length;
    ring->used_length = 0;
    ring->read_idx = ring->write_idx = 0;
    return 0;
}

int kvs_ring_buffer_destory(kvs_ring_buffer_t *ring){
    if(ring == NULL) return -1;
    if(ring->buffer != NULL){
        kvs_free(ring->buffer);
    }
    ring->buffer = NULL;
    ring->buffer_length = 0;
    ring->free_length = ring->used_length = 0;
    ring->read_idx = ring->write_idx = 0;
    return 0;
}

int kvs_ring_buffer_mv_data(kvs_ring_buffer_t *dest, kvs_ring_buffer_t *src){
    if(dest == NULL || src == NULL || dest->buffer == NULL || src->buffer == NULL) return -1;
    if(dest->free_length < src->used_length) return -2;
    if(src->used_length == 0) return 1;
    if(src->read_idx < src->write_idx){
        memcpy(dest->buffer, src->buffer + src->read_idx, src->used_length);
    }
    else{
        unsigned int front_part_len = src->buffer_length - src->read_idx;
        memcpy(dest->buffer, src->buffer + src->read_idx, front_part_len);
        memcpy(dest->buffer + front_part_len, src->buffer, src->used_length - front_part_len);
    }
    dest->free_length = dest->buffer_length - src->used_length;
    dest->used_length = src->used_length;
    dest->write_idx += src->used_length;
    return 0;
}

int kvs_ring_buffer_extend(kvs_ring_buffer_t *ring){
    kvs_ring_buffer_t old = *ring;
    unsigned int new_buffer_length = old.buffer_length >= 1024 ? old.buffer_length + 128 : old.buffer_length * 2;
    if(0 != kvs_ring_buffer_init(ring, new_buffer_length)) return -1;
    kvs_ring_buffer_mv_data(ring, &old);
    kvs_ring_buffer_destory(&old);
    return 0;
}

int kvs_ring_buffer_append(kvs_ring_buffer_t *ring, char *data, unsigned int length){
    if(ring == NULL || ring->buffer == NULL|| data == NULL || length == 0) return -1;
    while(ring->free_length < length){
        if(kvs_ring_buffer_extend(ring) != 0) return -2;
    }
    unsigned int tail_length = ring->buffer_length - ring->write_idx;
    if(tail_length < length){
        memcpy(ring->buffer + ring->write_idx, data, tail_length);
        memcpy(ring->buffer, data + tail_length, length - tail_length);
        ring->write_idx = length - tail_length;
    }
    else{
        memcpy(ring->buffer + ring->write_idx, data, length);
        ring->write_idx += length;
    }

    ring->free_length -= length;
    ring->used_length += length;
    ring->write_idx %= ring->buffer_length;

    return 0;
}


int kvs_ring_buffer_read(kvs_ring_buffer_t *ring, unsigned int read_len, char *read_buffer){
    if(ring == NULL || ring->buffer == NULL || read_buffer == NULL) return -1;
    unsigned int len = read_len < ring->used_length ? read_len : ring->used_length;
    if(len != 0){
        unsigned int tail_len = ring->buffer_length - ring->read_idx;
        if(ring->read_idx < ring->write_idx || len <= tail_len){
            memcpy(read_buffer, ring->buffer + ring->read_idx, len);
        }
        else{
            memcpy(read_buffer, ring->buffer + ring->read_idx, tail_len);
            unsigned int left_len = len - tail_len;
            memcpy(read_buffer + tail_len, ring->buffer, left_len);
        }
        return len;
    }
    return 0;
}

int kvs_ring_buffer_forward(kvs_ring_buffer_t *ring, unsigned int step){
    if(ring == NULL || ring->buffer == NULL || step == 0) return -1;
    unsigned int forward_step = step <= ring->used_length ? step : ring->used_length;
    ring->free_length += forward_step;
    ring->used_length -= forward_step;
    ring->read_idx = (ring->read_idx + forward_step) % ring->buffer_length;
    return forward_step;
}

int kvs_ring_buffer_get_data_len(kvs_ring_buffer_t *ring){
    if(ring == NULL) return -1;
    return ring->used_length;
}


int kvs_ring_buffer_tail(kvs_ring_buffer_t *ring){
    // return value: <0 error; else tail character of ring
    if(ring == NULL ) return -1;
    if(ring->used_length == 0) return -2;
    int tail_idx = (ring->write_idx - 1 + ring->buffer_length )% ring->buffer_length;
    return ring->buffer[tail_idx];
}


int kvs_ring_buffer_clear(kvs_ring_buffer_t *ring){
    if(ring == NULL) return -1;
    ring->free_length = ring->buffer_length;
    ring->used_length = 0;
    ring->read_idx = 0;
    ring->write_idx = 0;
    return 0;
}