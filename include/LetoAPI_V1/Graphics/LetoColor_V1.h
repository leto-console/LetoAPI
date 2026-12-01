/**
 * @file LetoColor_V1.h
 * @date Sep 13, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_GRAPHICS_LETO_COLOR_V1_H_
#define INC_LETO_API_V1_GRAPHICS_LETO_COLOR_V1_H_

#include <stdint.h>

#include <LetoABI/LetoABI_Layout.h>

// Четыре однобайтовых поля: размер и выравнивание заданы составом,
// упаковывать здесь нечего.

/**
 * @brief RGB Color structure
 */
typedef struct LetoColor_V1
{
    uint8_t R;          ///< Red component (0-255)
    uint8_t G;          ///< Green component (0-255)
    uint8_t B;          ///< Blue component (0-255)
    uint8_t A;          ///< Alpha component: (0=Transparent, 255=full opaque)

} LetoColor_V1;

LETO_ABI_SIZE(LetoColor_V1, 4, 4);
LETO_ABI_ALIGN(LetoColor_V1, 1, 1);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<LetoColor_V1>::value, "LetoColor_V1 must be a standard layout type");
#endif

#endif
