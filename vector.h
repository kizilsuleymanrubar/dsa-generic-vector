#ifndef VECTOR_H
#define VECTOR_H


#include <stddef.h>
#include <stdbool.h>

#define VECTOR_MAX_ELEM_SIZE        32U

typedef struct Vector Vector_t;


Vector_t* Vector_Create(size_t elemSize);
void Vector_Destroy(Vector_t **self);
bool Vector_PushBack(Vector_t *self, const void *elem);
bool Vector_PopBack(Vector_t *self, void *out);
void Vector_Clear(Vector_t *self);
size_t Vector_Size(const Vector_t *self);
size_t Vector_Capacity(const Vector_t *self);

#define VECTOR_DEFINE(Name, T)                                                 \
    _Static_assert(sizeof(T) > 0 && sizeof(T) <= VECTOR_MAX_ELEM_SIZE,         \
    "Vector element size exceeds VECTOR_MAX_ELEM_SIZE");                       \
    static inline Vector_t* Name##_Create(void)                                \
    { return Vector_Create(sizeof(T)); }                                       \
    static inline void Name##_Destroy(Vector_t **self)                         \
    { Vector_Destroy(self); }                                                  \
    static inline bool Name##_PushBack(Vector_t *self, const T *elem)          \
    { return Vector_PushBack(self, elem); }                                    \
    static inline bool Name##_PopBack(Vector_t *self, T *out)                  \
    { return Vector_PopBack(self, out); }                                      \
    static inline void Name##_Clear(Vector_t *self)                            \
    { Vector_Clear(self); }                                                    \
    static inline size_t Name##_Size(const Vector_t *self)                     \
    { return Vector_Size(self); }                                              \
    static inline size_t Name##_Capacity(const Vector_t *self)                 \
    { return Vector_Capacity(self); }


#endif /* VECTOR_H */
