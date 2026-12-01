/**
 * @file LetoABI_Layout.h
 * @date Dec 01, 2026
 * @author Rakhimov T.
 *
 * @brief Compile-time guards for the layout of the public ABI structures
 *
 * The ABI structures travel between separately built binaries (console, OS
 * layer, game library), so their size, alignment and the offset of every
 * function pointer are part of the contract. Neither compiler defaults nor a
 * stray `#pragma pack` may change them unnoticed:
 *
 * - a moved pointer offset breaks already built games;
 * - a function pointer on a non-naturally aligned offset is rejected by ld64
 *   on arm64 ("pointer not aligned in '___leto_exec_info__'"), while x86_64
 *   links the same object and only breaks at run time, if ever.
 *
 * The expected sizes are recorded for 4- and 8-byte pointers separately, so a
 * compiler or ABI switch fails the build instead of shipping a silent change.
 */

#ifndef INC_LETO_ABI_LAYOUT_H_
#define INC_LETO_ABI_LAYOUT_H_

#include <stddef.h>

/*
    LetoAPI headers are consumed from C++ and from C (LetoAPI itself builds
    *.c), including MSVC. Where the language has no static assertion the
    guards degrade to no-ops instead of producing invalid tokens: an
    unverifiable layout is better than a header that does not compile.
*/
#if defined(__cplusplus)

#  define LETO_STATIC_ASSERT(cond, msg) static_assert(cond, msg)
#  define LETO_ALIGNOF(type) (alignof(type))

#elif defined(_MSC_VER)

#  define LETO_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#  define LETO_ALIGNOF(type) (__alignof(type))

#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L

#  define LETO_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#  define LETO_ALIGNOF(type) (_Alignof(type))

#else

#  define LETO_STATIC_ASSERT(cond, msg) extern int leto_abi_layout_unchecked
#  define LETO_ALIGNOF(type) 0

#endif

/// Size of a pointer — the only quantity the ABI layout depends on
#define LETO_ABI_POINTER_BYTES (sizeof(void*))

/// Size of an ABI structure, recorded for 32- and 64-bit targets
#define LETO_ABI_SIZE(type, size_on_32, size_on_64)                         \
    LETO_STATIC_ASSERT(LETO_ABI_POINTER_BYTES == 4                          \
        ? sizeof(type) == (size_on_32)                                      \
        : sizeof(type) == (size_on_64),                                     \
        #type ": size differs from the recorded ABI layout")

/// Alignment of an ABI structure, recorded for 32- and 64-bit targets
#define LETO_ABI_ALIGN(type, align_on_32, align_on_64)                      \
    LETO_STATIC_ASSERT(LETO_ABI_POINTER_BYTES == 4                          \
        ? LETO_ALIGNOF(type) == (align_on_32)                               \
        : LETO_ALIGNOF(type) == (align_on_64),                              \
        #type ": alignment differs from the recorded ABI layout")

/// A function pointer must sit on an offset that is a multiple of pointer size
#define LETO_ABI_POINTER_AT(type, member)                                   \
    LETO_STATIC_ASSERT(offsetof(type, member) % LETO_ABI_POINTER_BYTES == 0, \
        #type "." #member ": function pointer is not naturally aligned")

#endif /* INC_LETO_ABI_LAYOUT_H_ */
