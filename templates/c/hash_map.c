#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef enum {
    HASH_EMPTY,
    HASH_OCCUPIED,
    HASH_DELETED
} HashState;

typedef struct {
    int key;
    int value;
    HashState state;
} HashEntry;

typedef struct {
    HashEntry *entries;
    size_t capacity;
} IntHashMap;

IntHashMap *hash_map_init(size_t capacity) {
    if (capacity > SIZE_MAX / sizeof(HashEntry))
        return NULL;

    IntHashMap *map = malloc(sizeof(*map));
    if (!map)
        return NULL;

    *map = (IntHashMap){.capacity = capacity};
    if (capacity == 0)
        return map;

    map->entries = malloc(capacity * sizeof(*map->entries));
    if (!map->entries) {
        free(map);
        return NULL;
    }
    for (size_t i = 0; i < capacity; i++)
        map->entries[i].state = HASH_EMPTY;
    return map;
}

void hash_map_free(IntHashMap *map) {
    if (map) {
        free(map->entries);
        free(map);
    }
}

/* Return the matching entry, or the first slot available for insertion. */
static HashEntry *hash_map_slot(const IntHashMap *map, int key) {
    if (map->capacity == 0)
        return NULL;

    uint32_t hash = (uint32_t)key;
    hash = (hash ^ (hash >> 16)) * UINT32_C(0x7feb352d);
    hash = (hash ^ (hash >> 15)) * UINT32_C(0x846ca68b);
    hash ^= hash >> 16;

    size_t index = hash % map->capacity;
    HashEntry *deleted = NULL;

    for (size_t i = 0; i < map->capacity; i++) {
        HashEntry *entry = &map->entries[index];
        if (entry->state == HASH_EMPTY)
            return deleted ? deleted : entry;
        if (entry->state == HASH_OCCUPIED && entry->key == key)
            return entry;
        if (entry->state == HASH_DELETED && !deleted)
            deleted = entry;

        if (++index == map->capacity)
            index = 0;
    }
    return deleted;
}

bool hash_map_put(IntHashMap *map, int key, int value) {
    HashEntry *entry = hash_map_slot(map, key);
    if (!entry)
        return false;

    *entry = (HashEntry){.key = key, .value = value, .state = HASH_OCCUPIED};
    return true;
}

bool hash_map_get(const IntHashMap *map, int key, int *out) {
    const HashEntry *entry = hash_map_slot(map, key);
    if (!entry || entry->state != HASH_OCCUPIED)
        return false;

    *out = entry->value;
    return true;
}

bool hash_map_remove(IntHashMap *map, int key) {
    HashEntry *entry = hash_map_slot(map, key);
    if (!entry || entry->state != HASH_OCCUPIED)
        return false;
    entry->state = HASH_DELETED;
    return true;
}
