#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

enum HashSlotState {
    HASH_EMPTY,
    HASH_OCCUPIED,
    HASH_DELETED
};

/* Key must be an integer type. */
#define HASH_MAP_DEFINE(Key, Value, Name)                                       \
    _Static_assert((Key)1 / 2 == 0, #Name ": Key must be an integer type");     \
                                                                                \
    struct Name##_entry {                                                       \
        Key key;                                                                \
        Value value;                                                            \
        enum HashSlotState state;                                               \
    };                                                                          \
                                                                                \
    struct Name {                                                               \
        struct Name##_entry *entries;                                           \
        size_t capacity;                                                        \
    };                                                                          \
                                                                                \
    struct Name *Name##_init(size_t capacity) {                                 \
        if (capacity > SIZE_MAX / sizeof(struct Name##_entry))                  \
            return NULL;                                                        \
                                                                                \
        struct Name *map = malloc(sizeof(*map));                                \
        if (!map)                                                               \
            return NULL;                                                        \
                                                                                \
        *map = (struct Name){.capacity = capacity};                             \
        if (capacity == 0)                                                      \
            return map;                                                         \
                                                                                \
        map->entries = malloc(capacity * sizeof(*map->entries));                \
        if (!map->entries) {                                                    \
            free(map);                                                          \
            return NULL;                                                        \
        }                                                                       \
        for (size_t i = 0; i < capacity; i++)                                   \
            map->entries[i].state = HASH_EMPTY;                                 \
        return map;                                                             \
    }                                                                           \
                                                                                \
    void Name##_free(struct Name *map) {                                        \
        if (map) {                                                              \
            free(map->entries);                                                 \
            free(map);                                                          \
        }                                                                       \
    }                                                                           \
                                                                                \
    /* Return the matching entry, or the first slot available for insertion. */ \
    static struct Name##_entry *Name##_slot(const struct Name *map, Key key) {  \
        if (map->capacity == 0)                                                 \
            return NULL;                                                        \
                                                                                \
        uint64_t hash = (uint64_t)key;                                          \
        hash = (hash ^ (hash >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);            \
        hash = (hash ^ (hash >> 27)) * UINT64_C(0x94d049bb133111eb);            \
        hash ^= hash >> 31;                                                     \
                                                                                \
        size_t index = hash % map->capacity;                                    \
        struct Name##_entry *deleted = NULL;                                    \
                                                                                \
        for (size_t i = 0; i < map->capacity; i++) {                            \
            struct Name##_entry *entry = &map->entries[index];                  \
            if (entry->state == HASH_EMPTY)                                     \
                return deleted ? deleted : entry;                               \
            if (entry->state == HASH_OCCUPIED && entry->key == key)             \
                return entry;                                                   \
            if (entry->state == HASH_DELETED && !deleted)                       \
                deleted = entry;                                                \
                                                                                \
            if (++index == map->capacity)                                       \
                index = 0;                                                      \
        }                                                                       \
        return deleted;                                                         \
    }                                                                           \
                                                                                \
    bool Name##_put(struct Name *map, Key key, Value value) {                   \
        struct Name##_entry *entry = Name##_slot(map, key);                     \
        if (!entry)                                                             \
            return false;                                                       \
                                                                                \
        *entry = (struct Name##_entry){                                         \
            .key = key, .value = value, .state = HASH_OCCUPIED};                \
        return true;                                                            \
    }                                                                           \
                                                                                \
    bool Name##_get(const struct Name *map, Key key, Value *out) {              \
        const struct Name##_entry *entry = Name##_slot(map, key);               \
        if (!entry || entry->state != HASH_OCCUPIED)                            \
            return false;                                                       \
                                                                                \
        *out = entry->value;                                                    \
        return true;                                                            \
    }                                                                           \
                                                                                \
    bool Name##_remove(struct Name *map, Key key) {                             \
        struct Name##_entry *entry = Name##_slot(map, key);                     \
        if (!entry || entry->state != HASH_OCCUPIED)                            \
            return false;                                                       \
        entry->state = HASH_DELETED;                                            \
        return true;                                                            \
    }

#ifndef HASH_MAP_NO_DEFAULT
HASH_MAP_DEFINE(int, int, IntHashMap)
#endif
