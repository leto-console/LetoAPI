/**
 * @file MathAPI.h
 * @date May 30, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_MATH_MATH_API_V1_H_
#define INC_LETO_API_V1_MATH_MATH_API_V1_H_

#include <stdint.h>
#include <stdbool.h>

#include <LetoABI/LetoABI_Layout.h>

// Только указатели на функции: при естественном выравнивании размер равен
// числу полей, умноженному на размер указателя. Промежутков, которые мог бы
// убрать `pack`, здесь нет, а размер зафиксирован ниже.

/// Mathematical functions
typedef struct MathAPI_V1
{
    /// Arccosine function
    float (*const acosf)(float x);

    /// Arcsine function
    float (*const asinf)(float x);

    /// Arctangent function
    float (*const atanf)(float x);
    
    /// Arctangent function with two arguments
    float (*const atan2f)(float y, float x);

    /// @brief Cosine function
    float (*const cosf)(float x);

    /// @brief Sine function
    float (*const sinf)(float x);

    /// @brief Tangent function
    float (*const tanf)(float x);

    /// @brief Round down to nearest integer
    float (*const floorf)(float x);

    /// @brief Round up to nearest integer
    float (*const ceilf)(float x);

    /// @brief Round to nearest integer
    float (*const roundf)(float x);

    /// @brief Square root
    float (*const sqrtf)(float x);

    /// @brief Power function
    float (*const powf)(float x, float y);

    /// @brief Absolute value
    float (*const fabs)(float x);

    /// @brief Hypotenuse calculation
    float (*const hypotf)(float x, float y);

    /// @brief Exponential function
    float (*const expf)(float x);

    /// @brief Natural logarithm
    float (*const logf)(float x);

    /// @brief Floating-point remainder of division
    float (*const fmodf)(float x, float y);

    /// @brief Sign copysign function
    float (*const copysignf)(float number, float sign);

    /// @brief Check if value is NaN
    bool (*const isnanf)(float x);

    /// @brief Check if value is infinity
    bool (*const isinff)(float x);
    
} MathAPI_V1;

LETO_ABI_SIZE(MathAPI_V1, 80, 160);
LETO_ABI_ALIGN(MathAPI_V1, 4, 8);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<MathAPI_V1>::value, "MathAPI_V1 must be a standard layout type");
#endif

#endif /* INC_LETO_API_V1_MATH_MATH_API_V1_H_ */
