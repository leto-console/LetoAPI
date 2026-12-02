/**
 * @file AppEvent.h
 * @date Jun 02, 2026
 * @author Rakhimov T.
 */

#ifndef INC_ABI_APP_EVENT_H_
#define INC_ABI_APP_EVENT_H_

#include <stdint.h>
#include <stdbool.h>

#include <LetoABI/AppEventSources.h>
#include <LetoABI/LetoABI_Layout.h>

/**
 * @brief Application event structure
 */
typedef struct AppEvent
{
	/// Event source (values from AppEventSources)
	uint16_t source;
	
	/// Event identifier
	uint16_t id;
	
	/// Event payload data
	uint32_t data;
} 
AppEvent;

/// Event payload is passed by value through the ABI; layout is fixed at 8 bytes
LETO_ABI_SIZE(AppEvent, 8, 8);
LETO_ABI_ALIGN(AppEvent, 4, 4);

/**
 * @brief Function pointer type for comparing two events
 */
typedef bool (*AppEventComparator)(const AppEvent* e1, const AppEvent* e2);

#endif /* INC_ABI_APP_EVENT_H_ */
