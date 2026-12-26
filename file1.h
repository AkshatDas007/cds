#ifndef CDS_VECTOR_H
#define CDS_VECTOR_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    unsigned char *data;
    size_t size;
    size_t capacity;
    size_t elem_size;
} Vector;

void vector_init(Vector *v, size_t elem_size);
void vector_free(Vector *v);
bool vector_push(Vector *v, const void *elem);
bool vector_pop(Vector *v, void *out);
void *vector_at(const Vector *v, size_t i);
bool vector_set(Vector *v, size_t i, const void *elem);

#endif
