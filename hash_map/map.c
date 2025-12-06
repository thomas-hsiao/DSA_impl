
#include "map.h"
#include "stdio.h"

map_t *map_init(int bits) {
    map_t *map = malloc(sizeof(map_t));

    if (!map) return NULL;

    map->bits = bits;
    map->ht = malloc(sizeof(struct hlist_head) * MAP_HASH_SIZE(map->bits));

    if (map->ht) {
        for (int i = 0; i < MAP_HASH_SIZE(map->bits); ++i) 
            (map->ht)[i].first = NULL;
    } else {
        free(map);
        map = NULL;
    }

    return map;
}
static struct hash_key * find_key(map_t *map, int key) {
    struct hlist_head *head = &(map->ht)[hash(key, map->bits)];

    for (struct hlist_node *p = head->first; p; p->next) {
        struct hash_key *kn = container_of(p, struct hash_key, node);
        if (kn->key == key) 
            return kn;
    }

    return NULL;
}
void *map_get(map_t *map, int key) {
    struct hash_key *kn = find_key(map, key);
    return kn ? kn->data : NULL;
}
void map_add(map_t *map, int key, void *data) {
    struct hash_key *kn = find_key(map, key);
    if (kn) return;

    kn = malloc(sizeof(struct hash_key));
    kn->key = key;
    kn->data = data;

    struct hlist_head *h = &map->ht[hash(key, map->bits)];
    struct hlist_node *n = &kn->node;
    struct hlist_node *first = h->first;

    n->next = first;
    if (first)
        first->pprev = &n->next;

    h->first = n;
    n->pprev = &h->first;
}
void map_deinit(map_t *map){
    if (!map) return;

    for (int i = 0; i < MAP_HASH_SIZE(map->bits); ++i) {

        struct hlist_head *head = &map->ht[i];

        for (struct hlist_node *p = head->first; p; ) {
            struct hash_key *kn = container_of(p, struct hash_key, node);
            struct hlist_node *n = p;
            p = p->next;

            if (!n->pprev) 
                goto bail;  

            struct hlist_node *next = n->next;
            struct hlist_node **pprev = n->pprev;
            *pprev = next;  //想像目前在第一個node時，*pprev是取得head->first的位址，所以這就把first改指到next的位址去
            if (next)
                next->pprev = pprev;    //next有存在，就把next->pprev指到first去
            n->next = NULL;             //這裡形同n已斷開前後連結，所以把pointer都改NULL
            n->pprev = NULL;

        bail:
            free(kn->data);     //沒goto也一定執行到的free
            free(kn);
        }
    }

    free(map);
}

void map_test() {
    map_t *map = map_init(10);

    for (int i = 0; i < 10; ++i) {
        int *p = malloc(sizeof(int));
        *p = i + 2;
        map_add(map, i, p);
    }

    for (int i = 0; i < 10; ++i) {
        
        int *p = (int*)map_get(map, i);
        printf("%d\n", *p);
    }

    map_deinit(map);
}