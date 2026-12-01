/**
 * @file TextAPI.h
 * @date May 23, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_TEXT_TEXT_API_V1_H_
#define INC_LETO_API_V1_TEXT_TEXT_API_V1_H_

#include <stdint.h>
#include <stddef.h>

#include <LetoABI/LetoABI_Layout.h>

// Только указатели на функции: при естественном выравнивании размер равен
// числу полей, умноженному на размер указателя. Промежутков, которые мог бы
// убрать `pack`, здесь нет, а размер зафиксирован ниже.

/// Text processing functions
typedef struct TextAPI_V1
{
    /// Format text string
    int (*const FormatText)(char* const buffer, const size_t buffer_size, const char* const format, ...);

    /// Format floating-point value
    int (*const FormatFloat)(char* const buffer, const size_t buffer_size, const size_t fract_part, float value);

    /// Scan and parse text string
    int (*const ScanText)(char* const buffer, const size_t buffer_size, const char* const format, ...);
    
} TextAPI_V1;

LETO_ABI_SIZE(TextAPI_V1, 12, 24);
LETO_ABI_ALIGN(TextAPI_V1, 4, 8);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<TextAPI_V1>::value, "TextAPI_V1 must be a standard layout type");
#endif

#endif /* INC_LETO_API_V1_TEXT_TEXT_API_V1_H_ */
