/**
 * @file LetoAllocator_V1.h
 * @date Jul 30, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_GLOBALS_LETO_ALLOCATOR_V1_H_
#define INC_LETO_API_V1_GLOBALS_LETO_ALLOCATOR_V1_H_

#include <stdint.h>

#include <LetoABI/LetoABI_Layout.h>

// Два указателя на функции; размер следует размеру указателя.

typedef struct LetoAllocator_V1
{
    /**
     * @brief Allocate memory in application dynamic memory
     * 
     * @param size Size of allocated memory in bytes
     * @return Pointer to the allocated memory block
     */
    void* (*const Alloc)(uint32_t size);

    /**
     * @brief Free memory in application dynamic memory
     * 
     * @param ptr Pointer to the memory block
     */
    void (*const Free)(const void* ptr);
    
} LetoAllocator_V1;

LETO_ABI_SIZE(LetoAllocator_V1, 8, 16);
LETO_ABI_ALIGN(LetoAllocator_V1, 4, 8);
LETO_ABI_POINTER_AT(LetoAllocator_V1, Alloc);
LETO_ABI_POINTER_AT(LetoAllocator_V1, Free);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<LetoAllocator_V1>::value, "LetoAllocator_V1 must be a standard layout type");
#endif

#endif
