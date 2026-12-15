/* ------------------------------------------------------------------------------------------------------------------ */
/* Includes --------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

#include <zephyr/logging/log.h>

#include "data.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Defines ---------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

LOG_MODULE_REGISTER(DATA, LOG_LEVEL_INF);

/* ------------------------------------------------------------------------------------------------------------------ */
/* Typedefs --------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

/* ------------------------------------------------------------------------------------------------------------------ */
/* Private variables ------------------------------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------------------------------------------------ */

static data_t device_data = {0};

/* ------------------------------------------------------------------------------------------------------------------ */
/* Private function definitions ------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

/* ------------------------------------------------------------------------------------------------------------------ */
/* Public function definitions -------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

void set_device_id(const uint8_t id)
{
    device_data.device.id = id;
}

uint8_t get_device_id(void)
{
    return device_data.device.id;
}

void set_device_state(const bool state)
{
    device_data.device.state = state;
}

bool get_device_state(void)
{
    return device_data.device.state;
}

void set_pepper_spray_state(const bool state)
{
    device_data.belt.pepper_spray_state = state;
}

bool get_pepper_spray_state(void)
{
    return device_data.belt.pepper_spray_state;
}

void set_pepper_spray_usage(const bool usage)
{
    device_data.belt.pepper_spray_usage = usage;
}

bool get_pepper_spray_usage(void)
{
    return device_data.belt.pepper_spray_usage;
}

void set_body_inclination(const int8_t inclination)
{
    device_data.belt.body_inclination = inclination;
}

int8_t get_body_inclination(void)
{
    return device_data.belt.body_inclination;
}

void set_body_activity(const uint8_t activity)
{
    device_data.belt.body_activity = activity;
}

uint8_t get_body_activity(void)
{
    return device_data.belt.body_activity;
}

void set_location(const char *location)
{
    memcpy(device_data.room.location, location, strlen(location));
}

char* get_location(void)
{
    return device_data.room.location;
}

void set_rssi(const int8_t rssi)
{
    device_data.room.rssi = rssi;
}

int8_t get_rssi(void)
{
    return device_data.room.rssi;
}

void set_timestamp(const uint32_t timestamp)
{
    device_data.room.timestamp = timestamp;
}

uint32_t get_timestamp(void)
{
    return device_data.room.timestamp;
}
