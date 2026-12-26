#include "file1.h"

#include <assert.h>
#include <stdio.h>

int main(void)
{
    Vector v;
    vector_init(&v, sizeof(int));

    for(int i = 0; i < 100; i++)
        assert(vector_push(&v, &i));

    assert(*(int *)vector_at(&v, 50) == 50);
    assert(vector_at(&v, 100) == NULL);

    int out;
    assert(vector_pop(&v, &out) && out == 99);

    vector_free(&v);
    puts("Vector tests passed.");
    return 0;
}
