/**
 * @file LetoAPI_V1.h
 * @date May 22, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_LETO_API_V1_H_
#define INC_LETO_API_V1_LETO_API_V1_H_

#include <stdint.h>

#include <LetoAPI_V1/Text/TextAPI.h>
#include <LetoAPI_V1/Globals/GlobalsAPI.h>
#include <LetoAPI_V1/Web/WebAPI.h>
#include <LetoAPI_V1/User/UserAPI.h>
#include <LetoAPI_V1/Font/FontAPI.h>
#include <LetoAPI_V1/Math/MathAPI.h>
#include <LetoAPI_V1/Lobby/LobbyAPI.h>
#include <LetoAPI_V1/Bitmap/BitmapAPI.h>
#include <LetoAPI_V1/Graphics/GraphicsAPI.h>
#include <LetoAPI_V1/File/FileAPI.h>

#include <LetoABI/LetoABI_Layout.h>

// Только указатели на функции: при естественном выравнивании размер равен
// числу полей, умноженному на размер указателя. Промежутков, которые мог бы
// убрать `pack`, здесь нет, а размер зафиксирован ниже.

typedef struct LetoAPI_V1
{
#if LETO_API_V1_USE >= 0

    /// API version details
    const struct VersionAPI
    {
        uint16_t major;		///< Major API version
        uint16_t minor;		///< Minor API version
    }
    *const Version;

    /// Text processing functions
    const TextAPI_V1* const Text;
    
    /// Global context functions
    const GlobalsAPI_V1* const Globals;

    /// Network interaction functions
    const WebAPI_V1* const Web;

    /// User management functions
    const UserAPI_V1* const User;

    /// Font management functions
    const FontAPI_V1* const Font;

    /// Mathematical functions
    const MathAPI_V1* const Math;

    /// Game lobby management functions
    const LobbyAPI_V1* const Lobby;

    // Bitmap management functions
    const BitmapAPI_V1* const Bitmap;

    // Graphics functions
    const GraphicsAPI_V1* const Graphics;

    // File management functions
    const FileAPI_V1* const File;

#endif /* LETO_API_V1_USE */
} LetoAPI_V1;

LETO_ABI_SIZE(LetoAPI_V1, 44, 88);
LETO_ABI_ALIGN(LetoAPI_V1, 4, 8);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<LetoAPI_V1>::value, "LetoAPI_V1 must be a standard layout type");
#endif

#include <LetoAPI_V1/LetoAPI_V1_Instance.h>
#include <LetoAPI_V1/LetoAPI_V1_New.h>

#endif
