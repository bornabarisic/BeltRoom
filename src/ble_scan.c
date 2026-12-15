/* ------------------------------------------------------------------------------------------------------------------ */
/* Includes --------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

#include <stdbool.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/logging/log.h>

#include "data.h"

/* ------------------------------------------------------------------------------------------------------------------ */
/* Defines ---------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

LOG_MODULE_REGISTER(BLE_SCAN, LOG_LEVEL_INF);

#define SCAN_MIN_TIME			120 // N*0.625 = 75ms, N=120
#define SCAN_MAX_TIME			200 // N*0.625 = 125ms, N=200
#define SCAN_WINDOW				(SCAN_MAX_TIME - SCAN_MIN_TIME)
#define SCAN_TIMEOUT			0	// Set to zero to disble timeout
#define SCAN_INTERVAL_CODED		0 	// Set zero to use same as LE 1M PHY scan interval.
#define SCAN_WINDOW_CODED		0 	// Set zero to use same as LE 1M PHY scan window.

/* ------------------------------------------------------------------------------------------------------------------ */
/* Typedefs --------------------------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

/* ------------------------------------------------------------------------------------------------------------------ */
/* Private variables ------------------------------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------------------------------------------------ */

static struct bt_le_scan_param scan_params =
{
	.type           = BT_LE_SCAN_TYPE_ACTIVE,
	.options        = BT_LE_SCAN_OPT_FILTER_DUPLICATE,
	.interval       = SCAN_MIN_TIME,
	.window         = SCAN_WINDOW,
	.timeout        = SCAN_TIMEOUT,
	.interval_coded = SCAN_INTERVAL_CODED,
	.window_coded   = SCAN_WINDOW_CODED,
};

static uint16_t company_id = 0;
static data_t adv_data = {0};

/* ------------------------------------------------------------------------------------------------------------------ */
/* Private function definitions ------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

/**
 * @brief   Parse the manufacterer data from advertisement packet.
 *
 * @param   data        data comming from advertisement packet
 * @param   user_data   data passed by the user, not used
 * @return  bool        it will always return true
 */
static bool parse_manufacterer_data(struct bt_data *data, void *user_data)
{
    if (data->type == BT_DATA_MANUFACTURER_DATA)
    {
        if (data->data_len > 0)
        {
            company_id                       = (uint16_t)((data->data[0] << 0) | (data->data[1] << 8));
            adv_data.device.id               = (uint8_t)  (data->data[2]);
            adv_data.device.state            = (uint8_t)  (data->data[3]);
            adv_data.belt.pepper_spray_state = (uint8_t)  (data->data[4]);
            adv_data.belt.pepper_spray_usage = (uint8_t)  (data->data[5]);
            adv_data.belt.body_inclination   = (int8_t)   (data->data[6]);
            adv_data.belt.body_activity      = (uint8_t)  (data->data[7]);
        }
    }

    return true;
}

/**
 * @brief   BLE callback function for parsing advertisement data.
 *
 * @param   data        data comming from advertisement packet
 * @param   user_data   data passed by the user, not used
 * @return  bool        it will always return true
 */
static bool parse_adv_data(struct bt_data *data, void *user_data)
{
    const bt_addr_le_t *addr = user_data;

    switch (data->type)
    {
        case BT_DATA_MANUFACTURER_DATA:
            parse_manufacterer_data(data, (void *)addr);
            break;

        default:
            break;
    }

    return true;
}

/**
 * @brief   Callback function for BLE scan results.
 *
 * @param addr      pointer to the address of the device that was found
 * @param rssi      value of the RSSI (Received Signal Strength Indicator) in dBm
 * @param adv_type  type of advertisement (e.g., connectable, non-connectable)
 * @param buf       data buffer containing the advertisement data
 */
static void scan_cb(const bt_addr_le_t *addr, int8_t rssi, uint8_t adv_type, struct net_buf_simple *buf)
{
    company_id = 0;
    
    bt_data_parse(buf, parse_adv_data, (void *)addr);
    
    char addr_str[BT_ADDR_LE_STR_LEN];
    bt_addr_le_to_str(addr, addr_str, sizeof(addr_str));

    if (company_id == 0xFFFF)
    {
        adv_data.room.rssi = rssi;
        LOG_INF("BLE Addr: %s", addr_str);
        
        LOG_INF("Location %s", ROOM_LOCATION);
        set_location(ROOM_LOCATION);
        
        LOG_INF("RSSI: %d", adv_data.room.rssi);
        set_rssi(adv_data.room.rssi);

        LOG_INF("ID: %d", adv_data.device.id);
        set_device_id(adv_data.device.id);

        LOG_INF("State: %d", adv_data.device.state);
        set_device_state(adv_data.device.state);

        LOG_INF("Pepper spray state: %d", adv_data.belt.pepper_spray_state);
        set_pepper_spray_state(adv_data.belt.pepper_spray_state);

        LOG_INF("Pepper spray usage: %d", adv_data.belt.pepper_spray_usage);
        set_pepper_spray_usage(adv_data.belt.pepper_spray_usage);
        
        LOG_INF("Body inclination: %d", adv_data.belt.body_inclination);
        set_body_inclination(adv_data.belt.body_inclination);

        LOG_INF("Body activity: %d", adv_data.belt.body_activity);
        set_body_activity(adv_data.belt.body_activity);
    }
}


/* ------------------------------------------------------------------------------------------------------------------ */
/* Public function definitions -------------------------------------------------------------------------------------- */
/* ------------------------------------------------------------------------------------------------------------------ */

int32_t initiate_scanning(void)
{
    int32_t err = bt_le_scan_start(&scan_params, scan_cb);
    if (err)
    {
        LOG_INF("Scanning failed, error code: %d", err);
    }

    return err;
}
