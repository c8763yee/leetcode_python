#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define CAPACITY 1000
#define WORD_BITS 32
#define WORD_COUNT ((CAPACITY + WORD_BITS - 1) / WORD_BITS)

typedef struct {
    uint32_t exists[WORD_COUNT];
} SmallestInfiniteSet;

SmallestInfiniteSet *smallestInfiniteSetCreate()
{
    SmallestInfiniteSet *obj = malloc(sizeof(*obj));

    if (!obj)
        return NULL;

    memset(obj->exists, 0xff, sizeof(obj->exists));

    /* Clear padding bits */
    if (CAPACITY % WORD_BITS)
        obj->exists[WORD_COUNT - 1] =
            (1U << (CAPACITY % WORD_BITS)) - 1;

    return obj;
}

int smallestInfiniteSetPopSmallest(SmallestInfiniteSet *obj)
{
    for (int i = 0; i < WORD_COUNT; i++) {
        uint32_t word = obj->exists[i];

        if (!word)
            continue;

        int bit = __builtin_ctz(word);

        obj->exists[i] &= word - 1;

        return i * WORD_BITS + bit + 1;
    }

    return -1;
}

void smallestInfiniteSetAddBack(SmallestInfiniteSet *obj, int num)
{
    num--;

    obj->exists[num / WORD_BITS] |=
        1U << (num % WORD_BITS);
}

void smallestInfiniteSetFree(SmallestInfiniteSet *obj)
{
    free(obj);
}