#ifndef __KVS_RING_BUFFER_H__
#define __KVS_RING_BUFFER_H__

typedef struct kvs_ring_buffer_s{
    char            *buffer;
    unsigned int    buffer_length;
    unsigned int    free_length;
    unsigned int    used_length;
    unsigned int    read_idx;
    unsigned int    write_idx;
}kvs_ring_buffer_t;

int kvs_ring_buffer_init        (kvs_ring_buffer_t *ring, unsigned int length);
int kvs_ring_buffer_destory     (kvs_ring_buffer_t *ring);
int kvs_ring_buffer_append      (kvs_ring_buffer_t *ring, char *data, unsigned int length);
int kvs_ring_buffer_read        (kvs_ring_buffer_t *ring, unsigned int read_len, char *read_buffer);
int kvs_ring_buffer_forward     (kvs_ring_buffer_t *ring, unsigned int step);
int kvs_ring_buffer_get_data_len        (kvs_ring_buffer_t *ring);
int kvs_ring_buffer_tail                (kvs_ring_buffer_t *ring);
int kvs_ring_buffer_clear               (kvs_ring_buffer_t *ring);
#endif