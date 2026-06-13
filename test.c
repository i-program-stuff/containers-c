#include <stdio.h>

#include "vector.h"
#define HASH_IMPLEMENTATION
#include "hash.h"

MAKE_VECTOR_WITH(int, Vector, vector)

void test_hashmap() {
    HashSet set;
    hashset_init(&set);

    hashset_add(&set, 2);
    hashset_add(&set, 3);
    hashset_add(&set, 5);
    hashset_add(&set, 6);
    hashset_add(&set, 7);
    hashset_add(&set, 11);

    hashset_remove(&set, 6);
    hashset_remove(&set, 10);

    printf("Has 2: %d\n", hashset_has(&set, 2));
    printf("Has 4: %d\n", hashset_has(&set, 4));
    printf("Has 5: %d\n", hashset_has(&set, 5));
    printf("Has 6: %d\n", hashset_has(&set, 6));
    printf("Has 11: %d\n", hashset_has(&set, 11));

    hashset_free(&set);
}
    
void test_vector() {
    Vector vec;
    vector_init(&vec);

    int n = 100;

    for (int i = 0; i <= n; i++) {
        vector_append(&vec, i);
    }

    long long sum = 0;
    for (int i = 0; i <= n; i++) {
        sum += vec.items[i];
    }

    vector_free(&vec);
    printf("Sum: %lld\n", sum);
}

void test_collision() {
    HashSet set;
    hashset_init(&set);

    size_t n = 10000000;

    for (int i = 0; i < n; i++) {
        hashset_add(&set, i);
    }

    printf("Items Size: %zu\n", set.items.size);
    hashset_free(&set);
}

int main() {
    test_hashmap();
    test_vector();
    test_collision();
    return 0;
}
