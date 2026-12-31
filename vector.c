#include "vector.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>


#define VECTOR_INITIAL_CAPACITY     8U
#define VECTOR_MAX_CAPACITY         1024U
#define VECTOR_MAGIC                ((uintptr_t)0xD1A77A1Fu)


#ifdef VECTOR_ENABLE_ASSERT
  #define VECTOR_ASSERT(expr)  do { if (!(expr)) { __builtin_trap(); } } while (0)
#else
  #define VECTOR_ASSERT(expr)  ((void)sizeof(!(expr)))
#endif


struct Vector {
    uintptr_t key;
    uint8_t* data;
    size_t elemSize;
    size_t size;
    size_t capacity;
};


static inline uintptr_t makeKey(const Vector_t *self)
{
    return VECTOR_MAGIC ^ (uintptr_t)self;
}

static inline bool isValid(const Vector_t *self)
{
    return self != NULL && self->key == makeKey(self);
}

static inline uint8_t* elemAddr(const Vector_t *self, size_t index)
{
    return self->data + index * self->elemSize;
}

static bool grow(Vector_t *self)
{
    size_t newCapacity;
    uint8_t* newData;

    if (self->capacity >= VECTOR_MAX_CAPACITY)
        return false;

    if (self->capacity == 0) 
        newCapacity = VECTOR_INITIAL_CAPACITY;
    else if (self->capacity > VECTOR_MAX_CAPACITY / 2) 
        newCapacity = VECTOR_MAX_CAPACITY;
    else
        newCapacity = self->capacity * 2;

    newData = realloc(self->data, newCapacity * self->elemSize);
    if (newData == NULL) {
        return false;
    }

    self->data = newData;
    self->capacity = newCapacity;

    return true;
}


Vector_t* Vector_Create(size_t elemSize)
{
    Vector_t *self;

    VECTOR_ASSERT(elemSize > 0U && elemSize <= VECTOR_MAX_ELEM_SIZE);

    self = calloc(1, sizeof *self);
    if (self != NULL) {
        self->key = makeKey(self);
        self->elemSize = elemSize;
    }

    return self;
}


void Vector_Destroy(Vector_t **self)
{
    VECTOR_ASSERT(self != NULL);

    if (*self == NULL) {
        return;
    }
    VECTOR_ASSERT(isValid(*self));

    *(volatile uintptr_t *)&(*self)->key = 0;
    free((*self)->data);
    free(*self);
    *self = NULL;
}


bool Vector_PushBack(Vector_t *self, const void *elem)
{
    VECTOR_ASSERT(isValid(self));
    VECTOR_ASSERT(elem != NULL);

    if (self->size == self->capacity) {
        if (!grow(self)) {
            return false;
        }
    }

    memcpy(elemAddr(self, self->size), elem, self->elemSize);
    self->size++;

    return true;
}


bool Vector_PopBack(Vector_t *self, void *out)
{
    VECTOR_ASSERT(isValid(self));
    VECTOR_ASSERT(out != NULL);

    if (self->size == 0) {
        return false;
    }

    self->size--;
    memcpy(out, elemAddr(self, self->size), self->elemSize);

    return true;
}


void Vector_Clear(Vector_t *self)
{
    VECTOR_ASSERT(isValid(self));
    self->size = 0;
}


size_t Vector_Size(const Vector_t *self)
{
    VECTOR_ASSERT(isValid(self));
    return self->size;
}


size_t Vector_Capacity(const Vector_t *self)
{
    VECTOR_ASSERT(isValid(self));
    return self->capacity;
}
