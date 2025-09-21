#ifndef __SAND_BOX_H__
#define __SAND_BOX_H__

#include <stdlib.h>

typedef struct {
    int size;
    void **allocations;
} SandBox;

SandBox newSandBox() {
    SandBox box = {0, NULL};
    return box;
}

void *__sballoc(SandBox *box, int total_size) {
    if (box->size == 0) {
        box->size = 1;
        box->allocations = (void** )malloc(sizeof(void** ));
        box->allocations[0] = malloc(total_size);
        return box->allocations[0];
    }

    box->size++;
    box->allocations = (void** )realloc(box->allocations, sizeof(void** ) * box->size);
    box->allocations[box->size - 1] = malloc(total_size);
    return box->allocations[box->size - 1];
}

void __freebox(SandBox *box) {
    int i;

    for (i = 0; i < box->size; i++) {
        free(box->allocations[i]);
    }

    free(box->allocations);
    box->size = 0;
}

#define sballoc(box, dtype, size) (dtype* )__sballoc(&box, sizeof(dtype) * size)
#define freebox(box) __freebox(&box)

#endif