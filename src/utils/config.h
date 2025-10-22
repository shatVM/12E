#ifndef CONFIG_H
#define CONFIG_H

// Network Configuration
#define WIFI_RETRY_DELAY 5000
#define WIFI_MAX_RETRIES 10
#define HTTP_TIMEOUT 10000

// Sensor Configuration
#define SENSOR_READ_INTERVAL 30000  // Read sensors every 30 seconds
#define BATTERY_READ_INTERVAL 60000 // Read battery every minute

// Debug Configuration
#define DEBUG_ENABLED true
#define SERIAL_BAUD 115200

// Console JSON print mode: 0=RAW, 1=PRETTY, 2=TABLE
#define JSON_PRINT_MODE 1

// Enable ANSI colors in console output (may not work in Windows cmd without support)
#define CONSOLE_ANSI_COLORS true

// Table printing: dynamic table removed — use fixed 20-char columns
#define JSON_TABLE_DYNAMIC 0

#endif // CONFIG_H