#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/logging/log.h>

#include "ble_scan.h"

LOG_MODULE_REGISTER(MAIN, LOG_LEVEL_INF);

int main(void)
{
    int err = bt_enable(NULL);
    if (err)
    {
        LOG_ERR("Bluetooth init failed, error code: %d", err);
        return 0;
    }

    LOG_INF("Bluetooth initialized");

    initiate_scanning();

    while (1)
    {
        k_sleep(K_MSEC(1000));
    }

    return 0;
}
