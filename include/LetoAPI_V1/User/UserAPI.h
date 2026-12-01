/**
 * @file UserAPI_V1.h
 * @date May 24, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_USER_USER_API_V1_H_
#define INC_LETO_API_V1_USER_USER_API_V1_H_

#include <LetoAPI_V1/LetoAPI_V1_Def.h>

#include <LetoABI/LetoABI_Layout.h>

#include <stdint.h>
#include <stdbool.h>

// Только указатели на функции: при естественном выравнивании размер равен
// числу полей, умноженному на размер указателя. Промежутков, которые мог бы
// убрать `pack`, здесь нет, а размер зафиксирован ниже.

// User management functions
typedef struct UserAPI_V1
{    
    /// @brief Get avatar by identifier
    const LetoBitmap_V1* (*const GetAvatarByID)(uint32_t ID);

    /// @brief Get user space
    //NamedSpace* (*const GetUserSpace)();
    
} UserAPI_V1;

LETO_ABI_SIZE(UserAPI_V1, 4, 8);
LETO_ABI_ALIGN(UserAPI_V1, 4, 8);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<UserAPI_V1>::value, "UserAPI_V1 must be a standard layout type");
#endif

#endif
