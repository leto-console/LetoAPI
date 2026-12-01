/**
 * @file LetoApplication_V1.h
 * @date May 27, 2026
 * @author Rakhimov T.
 */

#ifndef INC_LETO_API_V1_APPLICATION_LETO_APPLICATION_V1_H_
#define INC_LETO_API_V1_APPLICATION_LETO_APPLICATION_V1_H_

#include <LetoAPI_V1/LetoAPI_V1_Def.h>

#include <cstdint>

#include <LetoABI/AppBinHeader.h>
#include <LetoABI/AppEvent.h>

#include <LetoABI/LetoABI_Layout.h>

#include <LetoAPI_V1/LetoAPI_V1.h>
#include <LetoAPI_V1/Application/LetoAppStatus_V1.h>
#include <LetoAPI_V1/Application/LetoResult_V1.h>

/**
 * @brief Leto OS application interface
 */
typedef struct LetoApplication_V1
{
	/// Executable application header
	AppBinHeader Header;

	/**
	 * @brief Initialize application
	 */
	LetoResult_V1 (*Init) (const LetoAPI_V1* api);
	
	/**
	 * @brief Clean up and release application resources
	 */
	LetoResult_V1 (*Clean) ();

	/**
	 * @brief Get current application status
	 */
	LetoAppStatus_V1 (*GetStatus) ();
	
	/**
	 * @brief Process incoming event
	 *
	 * @return 
	 * - `APP_SUCCESS` if event was successfully handled
	 * 
	 * - `APP_UNSUPPORT` if event is not supported by application
	 */
	LetoResult_V1 (*ProcessEvent) (AppEvent event);
	
	/**
	 * @brief Render application UI
	 */
	LetoResult_V1 (*Draw) (LetoScreen_V1* screen);
	
	/**
	 * @brief Execute background tasks or main loop iteration
	 */
	LetoResult_V1 (*Loop) ();
	
} LetoApplication_V1;

/*
    Заголовок занимает 84 байта, поэтому первый указатель ложится на смещение,
    кратное 8, только при естественном выравнивании. Под `pack(4)` он попадал на
    84, и ld64 на arm64 отказывался линковать игру.
*/
LETO_ABI_SIZE(LetoApplication_V1, 108, 136);
LETO_ABI_ALIGN(LetoApplication_V1, 4, 8);
LETO_ABI_POINTER_AT(LetoApplication_V1, Init);
LETO_ABI_POINTER_AT(LetoApplication_V1, Clean);
LETO_ABI_POINTER_AT(LetoApplication_V1, GetStatus);
LETO_ABI_POINTER_AT(LetoApplication_V1, ProcessEvent);
LETO_ABI_POINTER_AT(LetoApplication_V1, Draw);
LETO_ABI_POINTER_AT(LetoApplication_V1, Loop);

#ifdef __cplusplus
#include <type_traits>
static_assert(std::is_standard_layout<LetoApplication_V1>::value, "LetoApplication_V1 must be a standard layout type");
#endif

#endif
