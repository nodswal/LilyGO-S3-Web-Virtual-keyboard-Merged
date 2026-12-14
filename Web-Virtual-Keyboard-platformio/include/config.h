#ifndef CONFIG_H
#define CONFIG_H

// ==================== USER CONFIGURATION ====================

#define MASTER_USER      "admin"               // ← Change this (web login username)
#define MASTER_PASS      "password"            // ← Change this (web login password)

#define WIFI_SSID        "VirtualKeyboard"     // ← Name of Wi-Fi this board will create
#define WIFI_PASS        "12345678"            // ← Password (must be at least 8 characters)

// Show the Wi-Fi password and web login on the LCD. Anyone close enough to read
// the screen can see them. Keep values short (about 16 characters or less) so
// they fit beside their labels on the 160x80 display.
#define SHOW_CREDENTIALS_ON_LCD  true

#define HOSTNAME         "web-virtual-keyboard"
#define SERVER_PORT      80

// ============================================================

#define TYPE_DELAY_MS    40
#define CHORD_PRESS_MS   12  // how long a special key / chord is held before release

#define UART_RX_PIN      44
#define UART_TX_PIN      43
#define UART_BAUD        115200
#define UART_NUMBER      0

#define ENABLE_DISPLAY   true

#define FW_VERSION          "1.1.0"
#define STORAGE_VERSION     "2.0"

#define MAX_PRESET_LENGTH   64
#define MAX_VALUE_LENGTH    512   // a preset value (literal text + <TOKEN> keys)
#define MAX_JSON_SIZE       16384 // holds all the presets, adjust accordingly

#endif
