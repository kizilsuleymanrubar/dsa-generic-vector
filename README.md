# dsa-generic-vector

A small generic dynamic array for C. The struct is hidden behind an opaque pointer.

- Element size: up to 32 bytes
- Capacity: starts at 8, doubles as needed, up to 1024 elements

## Installation

Add `vector.h` and `vector.c` to your project.

## Basic usage

```c
#include <stdio.h>
#include "vector.h"

VECTOR_DEFINE(floatVector, float)

int main(void)
{
    Vector_t *v = floatVector_Create();
    if (v == NULL) {
        return 1;
    }

    const float values[] = { 23.5f, 24.1f, 22.8f, 25.0f };

    for (size_t i = 0; i < sizeof values / sizeof values[0]; i++) {
        floatVector_PushBack(v, &values[i]);
    }

    printf("Size: %zu\n", floatVector_Size(v));

    /* PopBack returns elements in reverse order. */
    while (floatVector_Size(v) > 0) {
        float out;
        floatVector_PopBack(v, &out);
        printf("%.1f\n", out);
    }

    floatVector_PushBack(v, &values[0]);
    floatVector_Clear(v);   /* size becomes 0, capacity is kept */

    floatVector_Destroy(&v);
    return 0;
}
```

## Storing structs

```c
#include <stdint.h>
#include <stdio.h>
#include "vector.h"

typedef struct {
    uint32_t time;
    float value;
} Sample_t;

VECTOR_DEFINE(sampleVector, Sample_t)

int main(void)
{
    Vector_t *v = sampleVector_Create();
    if (v == NULL) {
        return 1;
    }

    Sample_t s = { .time = 100U, .value = 3.3f };
    if (!sampleVector_PushBack(v, &s)) {
        printf("Push failed\n");   /* out of memory or capacity limit */
    }

    printf("%zu / %zu\n", sampleVector_Size(v), sampleVector_Capacity(v));

    sampleVector_Destroy(&v);
    return 0;
}
```

## Assertions

Parameter checks are disabled by default. Enabling them during development is recommended:

```sh
gcc -std=c11 -Wall -Wextra -DVECTOR_ENABLE_ASSERT main.c vector.c -o app
```
