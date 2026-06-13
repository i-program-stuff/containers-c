#ifndef HASH_H
#define HASH_H

#include "vector.h" // IWYU pragma: keep
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define UNUSED_PAIR SIZE_MAX

typedef uint64_t hash_t;

struct HashIndexPair {
    hash_t hash;
    size_t index;
    struct HashIndexPair* collision;
};

typedef struct HashIndexPair HashIndexPair;

typedef uint64_t TYPE;
DEFINE_VECTOR_WITH(TYPE, Items, items)

typedef struct {
    Items items;
    HashIndexPair* buckets;
    size_t size_exponent; // (bucket_size = 2^size_exponent)
} HashSet;

void hashset_init(HashSet* set);
void hashset_free(HashSet* set);
void hashset_add(HashSet* set, TYPE element);
void hashset_resize_if_needed(HashSet* set);
bool hashset_has(HashSet* set, TYPE element);
void hashset_remove(HashSet* set, TYPE element);

hash_t hash_bytes(const uint8_t* bytes, size_t size);

#endif

#ifdef HASH_IMPLEMENTATION

IMPLEMENT_VECTOR_WITH(TYPE, Items, items) // TYPE[]

void hashset_init(HashSet* set) {
    items_init(&set->items);
    set->size_exponent = 5; // Start with 32 buckets
    set->buckets = malloc(sizeof(HashIndexPair) * (1 << set->size_exponent));

    for (size_t i = 0; i < (1 << set->size_exponent); i++) {
        set->buckets[i] = (HashIndexPair) {
            .hash = UNUSED_PAIR,
            .index = UNUSED_PAIR,
            .collision = NULL,
        };
    }
}

void hashset_free_pairs(HashIndexPair* pairs) {
     while (pairs != NULL) {
        HashIndexPair* next_pair = pairs->collision;
        free(pairs);
        pairs = next_pair;
    }}

void hashset_free(HashSet* set) {
    items_free(&set->items);

    for (size_t i = 0; i < (1 << set->size_exponent); i++) {
        hashset_free_pairs(set->buckets[i].collision);
    }

    free(set->buckets);
}

// returns true if element should be added
bool hashset_bucket_add(HashSet* set, TYPE element, size_t index) {
    hash_t hash = hash_bytes((uint8_t*)&element, sizeof(TYPE));
    size_t modulo = hash & ((1 << set->size_exponent) - 1); // hash % bucket_size

    HashIndexPair* pairs = &set->buckets[modulo];

    if (pairs->index == UNUSED_PAIR) { // If the bucket is empty, add the element directly
        pairs->hash = hash;
        pairs->index = index;
        return true;
    }

    while (true) {
        if (pairs->hash == hash) { // Check if the element already exists in the bucket
            return false;
        }

        if (pairs->collision == NULL) {
            break;
        }

        pairs = pairs->collision;
    }

    HashIndexPair* new_pair = malloc(sizeof(HashIndexPair));
    new_pair->hash = hash;
    new_pair->index = index;
    new_pair->collision = NULL;
    pairs->collision = new_pair;

    return true;
}

void hashset_add(HashSet* set, TYPE element) {
    if (hashset_bucket_add(set, element, set->items.size)) {
        items_append(&set->items, element);
    }
    hashset_resize_if_needed(set);
}

bool hashset_has(HashSet* set, TYPE element) {
    hash_t hash = hash_bytes((uint8_t*)&element, sizeof(TYPE));
    size_t modulo = hash & ((1 << set->size_exponent) - 1);

    HashIndexPair* pairs = &set->buckets[modulo];

    // Check if the element already exists in the bucket
    do {
        if (pairs->hash == hash) {
            return true;
        }
        pairs = pairs->collision;
    } while (pairs != NULL);

    return false;
}

void hashset_resize_if_needed(HashSet* set) {
    // items.size > buckets_size/2
    if (set->items.size < (1 << (set->size_exponent - 1))) {
        return;
    }

    for (size_t i = 0; i < (1 << set->size_exponent); i++) {
        hashset_free_pairs(set->buckets[i].collision);
    }

    set->size_exponent++;

    size_t new_bucket_size = 1 << set->size_exponent;

    free(set->buckets);
    set->buckets = malloc(sizeof(HashIndexPair) * new_bucket_size);

    for (size_t i = 0; i < new_bucket_size; i++) {
        set->buckets[i] = (HashIndexPair) {
            .hash = UNUSED_PAIR,
            .index = UNUSED_PAIR,
            .collision = NULL,
        };
    }

    for (size_t i = 0; i < set->items.size; i++) {
        hashset_bucket_add(set, set->items.items[i], i);
    }
}

void hashset_remove(HashSet* set, TYPE element) {
    hash_t hash = hash_bytes((uint8_t*)&element, sizeof(TYPE));
    size_t modulo = hash & ((1 << set->size_exponent) - 1);

    HashIndexPair* pairs = &set->buckets[modulo];

    size_t index_to_remove = SIZE_MAX;
    HashIndexPair* previous_pair = NULL;

    while (pairs != NULL) {
        if (pairs->hash == hash) {
            index_to_remove = pairs->index;

            if (previous_pair != NULL) {
                previous_pair->collision = pairs->collision;
                free(pairs);

            } else if (pairs->collision == NULL) { 
                set->buckets[modulo] = (HashIndexPair) {
                    .hash = UNUSED_PAIR,
                    .index = UNUSED_PAIR,
                    .collision = NULL,
                };

            } else {
                HashIndexPair* next_pair = pairs->collision;
                set->buckets[modulo] = *next_pair;
                free(next_pair);
            }

            break;
        }

        previous_pair = pairs;
        pairs = pairs->collision;
    }

    if (index_to_remove >= set->items.size) {
        return;
    }

    // if the removed element is the last one, just decrease the size
    if (index_to_remove == set->items.size - 1) {
        set->items.size--;
        return;
    }

    // Move the last element to the removed index
    TYPE last_element = set->items.items[set->items.size - 1];
    set->items.items[index_to_remove] = last_element;
    set->items.size--;

    hash_t last_element_hash = hash_bytes((uint8_t*)&last_element, sizeof(TYPE));
    size_t last_element_modulo = last_element_hash & ((1 << set->size_exponent) - 1);

    // Update the index of the last element in the corresponding bucket
    HashIndexPair* last_element_pairs = &set->buckets[last_element_modulo];

    while (last_element_pairs != NULL) {
        if (last_element_pairs->hash == last_element_hash) {
            last_element_pairs->index = index_to_remove;
            break;
        }

        last_element_pairs = last_element_pairs->collision;
    }
}

hash_t hash_bytes(const uint8_t* bytes, size_t size) {
    hash_t hash = 0;

    for (size_t i = 0; i < size; i++) {
        hash = bytes[i] + (hash << 6) + (hash << 16) - hash;
    }

    return hash;
}

// hash_t hash_bytes(const uint8_t* bytes, size_t size) {
//     hash_t hash = 0xcbf29ce484222325;
//
//     for (size_t i = 0; i < size; i++) {
//         hash ^= bytes[i];
//         hash *= 0x100000001b3;
//     }
//
//     return hash;
// }

#endif
