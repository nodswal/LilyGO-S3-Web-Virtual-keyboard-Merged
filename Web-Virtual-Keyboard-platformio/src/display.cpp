#include "display.h"
#include "pinout.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include "config.h"
#include "globals.h"
#include "storage.h"

SPIClass spi_lcd(FSPI);
Adafruit_ST7735 tft(&spi_lcd, TFT_CS, TFT_DC, TFT_RST);

uint8_t chars_to_delete[MAX_LINES] = {0}; // stores chars from previous display_write_word() for right side

void display_write_word(uint16_t color, Align align, uint32_t line, const char *word)
{
    if (line + 1 > MAX_LINES)
    {
        return;
    }

    tft.setTextColor(color);

    if(align == Align::LEFT)
    {
        tft.setCursor(BORDER_OFFSET, DISPLAY_TOP_HW_OFFSET + (BORDER_OFFSET + (line * NEW_LINE_OFFSET)));
        tft.print(word);
    }
    else if(align == Align::RIGHT)
    {
        if(chars_to_delete[line] != 0)
        {
            tft.fillRect(
                DISPLAY_WIDTH - (BORDER_OFFSET + (chars_to_delete[line] * CHARACTER_WIDTH)), 
                DISPLAY_TOP_HW_OFFSET + (BORDER_OFFSET + (line * NEW_LINE_OFFSET)), 
                BORDER_OFFSET + (chars_to_delete[line] * CHARACTER_WIDTH), 
                NEW_LINE_OFFSET, 
                COLOR_BACKGROUND
            );
        }

        chars_to_delete[line] = strlen(word);

        tft.setCursor(DISPLAY_WIDTH - (BORDER_OFFSET + (strlen(word) * CHARACTER_WIDTH)), DISPLAY_TOP_HW_OFFSET + (BORDER_OFFSET + (line * NEW_LINE_OFFSET)));
        tft.print(word);
    }
}

void display_init()
{
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, LOW);

    spi_lcd.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);

    tft.initR(INITR_GREENTAB);
    tft.invertDisplay(true);
    tft.setRotation(3); 
    tft.fillScreen(COLOR_BACKGROUND);
    tft.setTextSize(1); 
    
    // Line layout (6 lines fit on the 160x80 panel):
    //   0 SSID       1 Wi-Fi password   2 web address (IP)
    //   3 web user   4 web password     5 firmware version + group/preset counts
    display_write_word(COLOR_THEME, Align::LEFT, 0, "SSID");
    display_write_word(COLOR_THEME, Align::LEFT, 1, "Wi-Fi PW");
    display_write_word(COLOR_THEME, Align::LEFT, 2, "Web IP");
    display_write_word(COLOR_THEME, Align::LEFT, 3, "User");
    display_write_word(COLOR_THEME, Align::LEFT, 4, "Password");
    display_write_word(COLOR_THEME, Align::LEFT, 5, "FW " FW_VERSION);

    display_write_word(COLOR_WHITE, Align::RIGHT, 0, WIFI_SSID);
#if SHOW_CREDENTIALS_ON_LCD
    display_write_word(COLOR_WHITE, Align::RIGHT, 1, WIFI_PASS);
    display_write_word(COLOR_WHITE, Align::RIGHT, 3, MASTER_USER);
    display_write_word(COLOR_WHITE, Align::RIGHT, 4, MASTER_PASS);
#else
    display_write_word(COLOR_WHITE, Align::RIGHT, 1, "(hidden)");
    display_write_word(COLOR_WHITE, Align::RIGHT, 3, "(hidden)");
    display_write_word(COLOR_WHITE, Align::RIGHT, 4, "(hidden)");
#endif
    display_write_word(COLOR_ERROR, Align::RIGHT, 2, "Starting...");

    display_update_counts();
}

void display_update_counts()
{
    char counts[24] = "";
    snprintf(counts, sizeof(counts), "G:%u P:%u", (unsigned)getGroupsCount(), (unsigned)getPresetsCount());
    display_write_word(COLOR_WHITE, Align::RIGHT, 5, counts);
}
