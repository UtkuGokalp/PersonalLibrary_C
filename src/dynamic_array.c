#include "dynamic_array.h"
#include <string.h>

//To implement new dynamic arrays, add it after the #define like the example.
//First parameter is the type and second parameter is the default value
//Example: IMPLEMENT_DA(int, 0)

//To use pointer types, make a new typedef alias
//typedef int* intp; //This should be defined in the header file, it is here just for the sake of example
//IMPLEMENT_DA(intp, NULL)

//Don't forget you also have to DEFINE_DA in dynamic_array.h

#define IMPLEMENT_DA(type, default_value)                                                          \
    typedef struct DynamicArray_##type                                                             \
    {                                                                                              \
        type* array;                                                                               \
        size_t capacity;                                                                           \
        size_t size;                                                                               \
    } DynamicArray_##type;                                                                         \
                                                                                                   \
    DynamicArray_##type* DA_##type##_create(void)                                                  \
    {                                                                                              \
        DynamicArray_##type* da = (DynamicArray_##type*)calloc(1, sizeof(DynamicArray_##type));    \
                                                                                                   \
        if (da == NULL)                                                                            \
        {                                                                                          \
            return NULL;                                                                           \
        }                                                                                          \
                                                                                                   \
        const size_t INITIAL_CAPACITY = 4;                                                         \
        da->capacity = INITIAL_CAPACITY;                                                           \
        da->array = (type*)calloc(da->capacity, sizeof(type));                                     \
        if (da->array == NULL)                                                                     \
        {                                                                                          \
            free(da);                                                                              \
            return NULL;                                                                           \
        }                                                                                          \
        da->size = 0;                                                                              \
                                                                                                   \
        return da;                                                                                 \
    }                                                                                              \
                                                                                                   \
    void __DA_##type##_expand(DynamicArray_##type* da)                                             \
    {                                                                                              \
        type* array = realloc(da->array, da->capacity * 2 * sizeof(type));                         \
        da->array = array;                                                                         \
        da->capacity = da->capacity * 2;                                                           \
    }                                                                                              \
                                                                                                   \
    void DA_##type##_add(DynamicArray_##type* da, type value)                                      \
    {                                                                                              \
        if (da->size >= da->capacity)                                                              \
        {                                                                                          \
            __DA_##type##_expand(da);                                                              \
        }                                                                                          \
                                                                                                   \
        da->array[da->size] = value;                                                               \
        da->size++;                                                                                \
    }                                                                                              \
                                                                                                   \
    void DA_##type##_remove_at(DynamicArray_##type* da, size_t index)                              \
    {                                                                                              \
        if (da == NULL)                                                                            \
        {                                                                                          \
            return;                                                                                \
        }                                                                                          \
                                                                                                   \
        if (da->size == 0)                                                                         \
        {                                                                                          \
            return;                                                                                \
        }                                                                                          \
                                                                                                   \
        if (index >= da->size)                                                                     \
        {                                                                                          \
            return;                                                                                \
        }                                                                                          \
                                                                                                   \
        for (size_t i = index; i < da->size - 1; i++)                                              \
        {                                                                                          \
            da->array[i] = da->array[i + 1];                                                       \
        }                                                                                          \
        da->size--;                                                                                \
    }                                                                                              \
                                                                                                   \
    void DA_##type##_remove(DynamicArray_##type* da, type value)                                   \
    {                                                                                              \
        if (da == NULL)                                                                            \
        {                                                                                          \
            return;                                                                                \
        }                                                                                          \
                                                                                                   \
        size_t i = 0;                                                                              \
        for (i = 0; i < da->size; i++)                                                             \
        {                                                                                          \
            if (!memcmp(da->array + i, &value, sizeof(type)))                                      \
            {                                                                                      \
                break;                                                                             \
            }                                                                                      \
        }                                                                                          \
                                                                                                   \
        if (i != da->size) /* If value was found */                                                \
        {                                                                                          \
            DA_##type##_remove_at(da, i);                                                          \
        }                                                                                          \
    }                                                                                              \
                                                                                                   \
    void DA_##type##_destroy(DynamicArray_##type* da)                                              \
    {                                                                                              \
        if (da == NULL)                                                                            \
        {                                                                                          \
            return;                                                                                \
        }                                                                                          \
                                                                                                   \
        free(da->array);                                                                           \
        free(da);                                                                                  \
    }                                                                                              \
                                                                                                   \
    size_t DA_##type##_capacity(const DynamicArray_##type* da)                                     \
    {                                                                                              \
        if (da == NULL)                                                                            \
        {                                                                                          \
            return 0;                                                                              \
        }                                                                                          \
        return da->capacity;                                                                       \
    }                                                                                              \
                                                                                                   \
    size_t DA_##type##_size(const DynamicArray_##type* da)                                         \
    {                                                                                              \
        if (da == NULL)                                                                            \
        {                                                                                          \
            return 0;                                                                              \
        }                                                                                          \
        return da->size;                                                                           \
    }                                                                                              \
                                                                                                   \
    type DA_##type##_element_at(const DynamicArray_##type* da, size_t index)                       \
    {                                                                                              \
        if (da == NULL || index >= da->size)                                                       \
        {                                                                                          \
            return default_value;                                                                  \
        }                                                                                          \
        return da->array[index];                                                                   \
    }


