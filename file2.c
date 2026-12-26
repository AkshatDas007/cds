#include "file1.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void vector_init(Vector *v, size_t elem_size){
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
    v->elem_size = elem_size;
}

void vector_free(Vector *v){
    free(v->data);
    vector_init(v, v->elem_size);
}

bool vector_push(Vector *v, const void *elem){
    if(v->size == v->capacity){
        size_t cap = v->capacity ? v->capacity * 2 : 8;
        if(cap > SIZE_MAX / v->elem_size)
            return false;

        unsigned char *data = malloc(cap * v->elem_size);
        if(!data)
            return false;
        if(v->size)
            memcpy(data, v->data, v->size * v->elem_size);

        /* elem may point into the old buffer, so copy before freezing */
        memcpy(data + v->size * v->elem_size, elem, v->elem_size);
        free(v->data);
        v->data = data;
        v->capacity = cap;
    } else{
        memcpy(v->data + v->size * v->elem_size, elem, v->elem_size);
    }
    v->size++;
    return true;
}

bool vector_pop(Vector *v, void *out){
    if(v->size == 0)
        return false;
    v->size--;
    if(out)
        memcpy(out, v->data + v->size * v->elem_size, v->elem_size);
    return true;
}

void *vector_at(const Vector *v, size_t i){
    return i < v->size ? v->data + i * v->elem_size : NULL;
}

bool vector_set(Vector *v, size_t i, const void *elem){
    void *slot = vector_at(v,i);
    if(!slot)
        return false;
    memmove(slot, elem, v->elem_size);
    return true;
}
