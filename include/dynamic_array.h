#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stdlib.h>

//To define new dynamic arrays and their functions, simply add it after the #define like below.
//The parameter is the type the dynamic array is going to hold
//DEFINE_DA(int)

//To use pointer types, you need to make a new typedef alias
//typedef int* intp;
//DEFINE_DA(intp)

//Don't forget you also have to IMPLEMENT_DA in dynamic_array.c

#define DEFINE_DA(type)                                                                            \
    typedef struct DynamicArray_##type DynamicArray_##type;                                        \
    DynamicArray_##type* DA_##type##_create(void);                                                 \
    void DA_##type##_add(DynamicArray_##type* da, type value);                                      \
    void DA_##type##_remove_at(DynamicArray_##type* da, size_t index);                             \
    void DA_##type##_remove(DynamicArray_##type* da, type value);                                   \
    void DA_##type##_destroy(DynamicArray_##type* da);                                             \
    size_t DA_##type##_capacity(const DynamicArray_##type* da);                                    \
    size_t DA_##type##_size(const DynamicArray_##type* da);                                        \
    type DA_##type##_element_at(const DynamicArray_##type* da, size_t index);



#endif // DYNAMIC_ARRAY_H
