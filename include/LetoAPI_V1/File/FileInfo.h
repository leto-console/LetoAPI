/**
 * @file FileInfo.h
 * @date Oct 06, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_FILE_FILE_INFO_H_
#define INC_LETO_API_V1_FILE_FILE_INFO_H_

#include <stdint.h>

#include <LetoABI/LetoABI_Layout.h>

/**
 * @brief File information
 */
typedef struct FileInfo_V1
{
#ifdef __STM32__
    char path[32];       ///< Directory path (null-terminated, max 31 chars + '\0')
    char filename[32];   ///< Filename (null-terminated)
#else
    char path[260];      ///< Directory path (null-terminated, max 259 chars + '\0')
    char filename[64];   ///< Filename (null-terminated)
#endif
    uint32_t size;       ///< File size in bytes (0 indicates directory or empty file)
} FileInfo_V1;

// Size depends on the platform: STM32 uses shorter paths.

#ifdef __STM32__
LETO_ABI_SIZE(FileInfo_V1, 68, 68);
#else
LETO_ABI_SIZE(FileInfo_V1, 328, 328);
#endif
LETO_ABI_ALIGN(FileInfo_V1, 4, 4);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<FileInfo_V1>::value, "FileInfo_V1 must be a standard layout type");
#endif

#endif /* INC_LETO_API_V1_FILE_FILE_INFO_H_ */
