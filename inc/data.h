#ifndef _BLE_SCAN_H
#define _BLE_SCAN_H

/* ------------------------------------------------------------------------------------------------------------------ */
/* Includes --------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

#include <stdint.h>

/* ------------------------------------------------------------------------------------------------------------------ */
/* Defines ---------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

#define ROOM_LOCATION   "Kitchen"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Typedefs --------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

typedef struct __attribute__((packed)) device_t
{
    uint8_t id;
    bool    state;
} device_t;

typedef struct __attribute__((packed)) belt_t
{
    bool    pepper_spray_state;
    bool    pepper_spray_usage;
    int8_t  body_inclination;
    uint8_t body_activity;
} belt_t;

typedef struct __attribute__((packed)) room_t
{
    char     location[14];
    int8_t   rssi;
    uint32_t timestamp;
} room_t;

typedef struct data_t
{
    device_t device;
    belt_t   belt;
    room_t   room;
} data_t;

/* ------------------------------------------------------------------------------------------------------------------ */
/* Public variable declarations ------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

/* ------------------------------------------------------------------------------------------------------------------ */
/* Public function declarations ------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

/**
 * @brief Set the device id
 *
 * @param id new device id
 */
void set_device_id(const uint8_t id);

/**
 * @brief Get the device id
 *
 * @return uint8_t
 */
uint8_t get_device_id(void);

/**
 * @brief Set the device state
 *
 * @param state new device state
 */
void set_device_state(const bool state);

/**
 * @brief Get the device state
 *
 * @return bool
 */
bool get_device_state(void);

/**
 * @brief Set the data pepper spray state
 *
 * @param state new pepper spray state
 */
void set_pepper_spray_state(const bool state);

/**
 * @brief Get the data pepper spray state
 *
 * @return bool
 */
bool get_pepper_spray_state(void);

/**
 * @brief Set the data pepper spray usage
 *
 * @param state new pepper spray usage
 */
void set_pepper_spray_usage(const bool state);

/**
 * @brief Get the data pepper spray usage
 *
 * @return bool
 */
bool get_pepper_spray_usage(void);

/**
 * @brief Set the body inclination
 *
 * @param state new body inclination
 */
void set_body_inclination(const int8_t inclination);

/**
 * @brief Get the body inclination
 *
 * @return int8_t
 */
int8_t get_body_inclination(void);

/**
 * @brief Set the body activity
 *
 * @param state new body activity
 */
void set_body_activity(const uint8_t activity);

/**
 * @brief Get the body activity
 *
 * @return uint8_t
 */
uint8_t get_body_activity(void);

/**
 * @brief Set the location
 * 
 * @param location new location
 */
void set_location(const char *location);

/**
 * @brief Get the location
 * 
 * @return char* 
 */
char* get_location(void);

/**
 * @brief Set the rssi
 *
 * @param rssi new rssi
 */
void set_rssi(const int8_t rssi);

/**
 * @brief Get the rssi
 *
 * @return int8_t
 */
int8_t get_rssi(void);

/**
 * @brief Set the timestamp
 *
 * @param timestamp new timestamp
 */
void set_timestamp(const uint32_t timestamp);

/**
 * @brief Get the timestamp
 *
 * @return uint32_t
 */
uint32_t get_timestamp(void);

#endif // _BLE_SCAN_H
