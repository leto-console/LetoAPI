/**
 * @file FontAPI_V1.h
 * @date May 30, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_FONT_FONT_API_V1_H_
#define INC_LETO_API_V1_FONT_FONT_API_V1_H_

#include <LetoAPI_V1/LetoAPI_V1_Def.h>
#include <LetoAPI_V1/Font/LetoFont_V1_Types.h>

#include <LetoABI/LetoABI_Layout.h>

#include <stdint.h>

/// Font management functions
typedef struct FontAPI_V1
{
    /**
     * @brief Get old-style font
     * 
     * @param[in] width Font width
     * @param[in] height Font height
     * @param[in] type Font type (0 - regular, 1 - small)
     */
    const LetoFont_V1* (*const GetFont)(uint32_t width, uint32_t height, uint32_t type);

    /**
     * @brief Find font
     * 
     * @param[in] height Font height
     * @param[in] type Font type
     */
    const LetoFont_V1* (*const FindFont)(uint8_t height, LetoFont_V1_Type type);

    /**
     * @brief Get height of font
     * 
     * @param[in] font Font instance
     */
    uint8_t (*const GetHeight)(const LetoFont_V1* font);

    /**
     * @brief Get type of font
     * 
     * @param[in] font Font instance
     */
    LetoFont_V1_Type (*const GetType)(const LetoFont_V1* font);

    /**
     * @brief Get default font
     */
    const LetoFont_V1* (*const GetDefaultFont)();

} FontAPI_V1;

LETO_ABI_SIZE(FontAPI_V1, 20, 40);
LETO_ABI_ALIGN(FontAPI_V1, 4, 8);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<FontAPI_V1>::value, "FontAPI_V1 must be a standard layout type");
#endif

#endif
