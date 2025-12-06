#ifndef MAP_H
#define MAP_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdlib.h>

struct hlist_node {
    struct hlist_node *next;
    struct hlist_node **pprev;
};

struct hlist_head {
    struct hlist_node *first;
};

typedef struct {
    int bits;
    struct hlist_head *ht;
} map_t;

struct hash_key {
    int key;
    void *data;
    struct hlist_node node;
};

#define MAP_HASH_SIZE(bits) (1 << bits)

#define container_of(ptr, type, member)                 \
    ({                                                  \
        void *__mptr = (void *) (ptr);                  \
        ((type *) (__mptr - offsetof(type, member)));   \
    })

#define GOLDEN_RATIO_32 0x61c88647

static inline unsigned int hash(unsigned int val, unsigned int bits) {
    return (val * GOLDEN_RATIO_32) >> (32 - bits);
}

map_t *map_init(int bits);

static struct hash_key * find_key(map_t *map, int key);
void *map_get(map_t *map, int key);
void map_add(map_t *map, int key, void *data);
void map_deinit(map_t *map);

void map_test();

#ifdef __cplusplus
}
#endif

#endif /* MAP_H */
