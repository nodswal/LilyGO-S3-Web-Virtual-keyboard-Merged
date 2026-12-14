#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "storage.h"
#include "globals.h"
#include "http_handlers.h"
#include "display.h"

bool connectWiFi()
{
    LogSerial.printf("[WiFi] Starting AP mode: \"%s\" ...\r\n", WIFI_SSID);

    WiFi.setHostname(HOSTNAME);
    WiFi.mode(WIFI_MODE_AP);

    if (!WiFi.softAP(WIFI_SSID, WIFI_PASS))
    {
        LogSerial.print("[WiFi] AP start FAILED (password must be 8-63 characters)\r\n");
        return false;
    }

    LogSerial.printf("[WiFi] AP Started! IP: %s\r\n", WiFi.softAPIP().toString().c_str());
    return true;
}

// ---------- Setup / Loop ----------
void setup()
{
	// UART for logging over an external USB-UART adapter (not CDC)
	LogSerial.begin(UART_BAUD, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
	delay(100);
	LogSerial.print("\r\n=== Web Keyboard Server ===\r\n");

	USB.begin();
	Serial.begin(115200);
	delay(200);
	Keyboard.begin();
	LogSerial.print("[USB] HID Keyboard ready\r\n");
	delay(200);

	// Check storage version and wipe if incompatible; ensures presets key exists
	storageInit();

#if ENABLE_DISPLAY
	display_init();

	if(connectWiFi())
	{
		// AP mode: the device's own address is softAPIP(); localIP() would be 0.0.0.0
		display_write_word(COLOR_OK, Align::RIGHT, 2, WiFi.softAPIP().toString().c_str());
	}
	else
	{
		display_write_word(COLOR_ERROR, Align::RIGHT, 2, "AP failed");
	}
#else
	(void)connectWiFi();
#endif

	// HTTP routes
	server.on("/", HTTP_GET, handleRoot);
	server.on("/type", HTTP_POST, handleType);
	server.on("/info", HTTP_GET, handleGetInfo);
	server.on("/presets", HTTP_GET, handleGetPresets);
	server.on("/presets", HTTP_POST, handlePostPreset);
	server.on("/presets", HTTP_DELETE, handleDeletePreset);
	server.on("/send", HTTP_POST, handleSendPreset);

	server.on("/favicon.ico", HTTP_GET, []()
	{
		server.send(204);
	});

	server.begin();
	LogSerial.print("[HTTP] Server started on port ");
	LogSerial.println(SERVER_PORT);
}

void loop()
{
	server.handleClient();
}
