#ifndef VECTOR_H
#define VECTOR_H

#include <stdlib.h> // IWYU pragma: keep
#include <stddef.h>
#include <assert.h>

#define DEFINE_VECTOR_WITH(TYPE, STRUCT_NAME, FUNCTION_PREFIX)                   \
    typedef struct {                                                             \
        TYPE* items;                                                             \
        size_t capacity;                                                         \
        size_t size;                                                             \
    } STRUCT_NAME;                                                               \
                                                                                 \
    void FUNCTION_PREFIX ## _init(STRUCT_NAME* vec);                             \
    void FUNCTION_PREFIX ## _init_with_capacity(STRUCT_NAME* vec, size_t cap);   \
    void FUNCTION_PREFIX ## _free(STRUCT_NAME* vec);                             \
    void FUNCTION_PREFIX ## _resize(STRUCT_NAME* vec, size_t new_cap);           \
    void FUNCTION_PREFIX ## _resize_automatically(STRUCT_NAME* vec);             \
    void FUNCTION_PREFIX ## _append(STRUCT_NAME* vec, TYPE item);                \
    void FUNCTION_PREFIX ## _remove(STRUCT_NAME* vec, size_t index);             \

#define IMPLEMENT_VECTOR_WITH(TYPE, STRUCT_NAME, FUNCTION_PREFIX)                \
    void FUNCTION_PREFIX ## _init(STRUCT_NAME* vec) {                            \
        FUNCTION_PREFIX ## _init_with_capacity(vec, 16);                         \
    }                                                                            \
                                                                                 \
    void FUNCTION_PREFIX ## _init_with_capacity(STRUCT_NAME* vec, size_t cap) {  \
        assert(cap > 0);                                                         \
        vec->capacity = cap;                                                     \
        vec->items = malloc(vec->capacity * sizeof(TYPE));                       \
        vec->size = 0;                                                           \
    }                                                                            \
                                                                                 \
    void FUNCTION_PREFIX ## _free(STRUCT_NAME* vec) {                            \
        free(vec->items);                                                        \
    }                                                                            \
                                                                                 \
    void FUNCTION_PREFIX ## _resize_automatically(STRUCT_NAME* vec) {            \
        /* same as multiplying by 1.5 */                                         \
        vec->capacity = vec->capacity + vec->capacity/2 + 1;                     \
        vec->items = realloc(vec->items, vec->capacity * sizeof(TYPE));          \
    }                                                                            \
                                                                                 \
    void FUNCTION_PREFIX ## _resize(STRUCT_NAME* vec, size_t new_cap) {          \
        assert(new_cap > vec->capacity);                                         \
        vec->capacity = new_cap;                                                 \
        vec->items = realloc(vec->items, vec->capacity * sizeof(TYPE));          \
    }                                                                            \
                                                                                 \
    void FUNCTION_PREFIX ## _append(STRUCT_NAME* vec, TYPE item) {               \
        if (vec->size >= vec->capacity) {                                        \
            FUNCTION_PREFIX ## _resize_automatically(vec);                       \
        }                                                                        \
        vec->items[vec->size] = item;                                            \
        vec->size++;                                                             \
    }                                                                            \
                                                                                 \
    void FUNCTION_PREFIX ## _remove(STRUCT_NAME* vec, size_t index) {            \
        assert(index < vec->size);                                               \
        for (size_t i = index; i < vec->size - 1; i++) {                         \
            vec->items[i] = vec->items[i + 1];                                   \
        }                                                                        \
        vec->size--;                                                             \
    }                                                                            \

#define MAKE_VECTOR_WITH(TYPE, STRUCT_NAME, FUNCTION_PREFIX)                     \
    DEFINE_VECTOR_WITH(TYPE, STRUCT_NAME, FUNCTION_PREFIX)                       \
    IMPLEMENT_VECTOR_WITH(TYPE, STRUCT_NAME, FUNCTION_PREFIX)                    \

#endif
