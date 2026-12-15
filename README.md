# BeltRoom

BeltRoom is a Zephyr-based Bluetooth Low Energy (BLE) observer for receiving
advertisement data from a belt device. It filters manufacturer-specific
advertisements, logs the decoded values, and keeps the latest values in a
shared in-memory data structure.

## What the code does

At startup, `main.c` enables Bluetooth and starts an active BLE scan. The
scanner continues running and processes advertisements that contain
manufacturer data with company ID `0xFFFF`. For each matching advertisement,
it:

- Reads the belt/device fields from the manufacturer data.
- Uses the advertisement's RSSI as the room RSSI.
- Sets the room location to the compile-time value.
- Logs the device address and decoded values.
- Updates the shared values exposed by the data module.

The scanner uses duplicate filtering and does not set a scan timeout.

## Manufacturer data format

The code expects the manufacturer data bytes in this order:

| Byte offset | Field | Type |
| --- | --- | --- |
| 0–1 | Company ID (`0xFFFF`, little-endian) | 16-bit unsigned |
| 2 | Device ID | 8-bit unsigned |
| 3 | Device state | Boolean |
| 4 | Pepper spray state | Boolean |
| 5 | Pepper spray usage | Boolean |
| 6 | Body inclination | 8-bit signed |
| 7 | Body activity | 8-bit unsigned |

The payload therefore needs at least 8 bytes for all fields used by the
parser. Boolean values are stored as bytes from the advertisement.

## Build and flash

Use the **nRF Connect for VS Code** extension with a configured nRF Connect SDK
toolchain:

1. Open this project folder in VS Code.
2. In the nRF Connect view, add a build configuration for the project and
   select the SDK/toolchain and target board.
3. Build the selected configuration from the nRF Connect view.
4. Connect and select the target device, then use the extension's **Flash**
   action to program it.

The available boards and setup requirements depend on the installed SDK and
connected hardware. See the [nRF Connect for VS Code documentation](https://docs.nordicsemi.com/bundle/nrf-connect-vscode/page/index.html)
for extension setup and workflow details.
