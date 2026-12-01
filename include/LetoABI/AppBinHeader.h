/**
 * @file AppBinHeader.h
 * @date May 27, 2026
 * @author Rakhimov T.
 */

#ifndef INC_ABI_APP_BIN_HEADER_H_
#define INC_ABI_APP_BIN_HEADER_H_

#include <stdint.h>

#include <LetoABI/LetoABI_Layout.h>

/// Standard binary executable type
#define LETO_EXECUTABLE_TYPE_BIN "LETO_EXEC_BIN"

/// Game binary executable type
#define LETO_EXECUTABLE_TYPE_GAME "LETO_EXEC_GAME"

#define LETO_EXECUTABLE_INFO_VAR_NAME __leto_exec_info__
#define LETO_EXECUTABLE_INFO_VAR_TEXT "__leto_exec_info__"

/**
 * @brief Information about the executable binary file (application)
 */
typedef struct AppBinHeader
{
	/// Magic string for validation
	char type[16] /*{ LETO_EXECUTABLE_TYPE_BIN }*/;

	/// API major version used by the application
	uint16_t api_version;

	/// Unique application identifier
	uint16_t id;
		
	/// Application name in English
	char en_name[32] {};
	
	/// Application name in Russian
	char ru_name[32] {};
} AppBinHeader;

/*
    Заголовок лежит первыми байтами бинарника, поэтому его размер — часть
    формата файла, а не деталь компилятора. `pack` не нужен: поля идут без
    промежутков и при естественном выравнивании (84 кратно 2).
*/
LETO_ABI_SIZE(AppBinHeader, 84, 84);
LETO_ABI_ALIGN(AppBinHeader, 2, 2);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<AppBinHeader>::value, "AppBinHeader must be a standard layout type");
#endif

#endif /* INC_ABI_APP_BIN_HEADER_H_ */
