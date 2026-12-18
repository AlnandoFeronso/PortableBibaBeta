
#include "ui.h"
#include "lcd.h"

// Temporary buffer for some of the ui elemetns
static uint8_t pixels[LCD_WIDTH_PX * LCD_HEIGHT_PX * BYTES_PER_PIXEL];

static void draw_top_bar(spi_device_handle_t lcd_spi)
{
    lcd_draw_rect_dma(lcd_spi, 0, 0, LCD_WIDTH_PX, TOP_BAR_HEIGHT, pixels);
}

static void draw_current_time(spi_device_handle_t lcd_spi, const char* current_time)
{
    lcd_draw_string(lcd_spi, CURRENT_TIME_X, PLAY_TIME_Y, current_time, TEXT_COLOR, BACKGROUND_COLOR);
}

static void draw_progress_bar(spi_device_handle_t lcd_spi)
{
    lcd_draw_rect_dma(lcd_spi, PROGRESS_BAR_X, PROGRESS_BAR_Y, PROGRESS_BAR_WIDTH, PROGRESS_BAR_HEIGHT, pixels);
}

static void draw_battery(spi_device_handle_t lcd_spi)
{
    lcd_draw_rect(lcd_spi, BATTERY_X, BATTERY_Y, BATTERY_WIDTH, BATTERY_HEIGHT, BATTERY_COLOR);
}

static void draw_play_icon(spi_device_handle_t lcd_spi)
{
    draw_icon(lcd_spi, LCD_WIDTH_PX - 70, 5, play_icon, ICON_DIMENSIONS, ICON_DIMENSIONS, 
        ICON_COLOR, BACKGROUND_COLOR);
}

static void draw_stop_icon(spi_device_handle_t lcd_spi)
{
    draw_icon(lcd_spi, LCD_WIDTH_PX - 63, 6, stop_icon, ICON_DIMENSIONS, ICON_DIMENSIONS, 
        ICON_COLOR, BACKGROUND_COLOR);
}

// Drawing the elements that change only when the song changes
static void draw_track_info(spi_device_handle_t lcd_spi, const uint8_t* cover_bitmap, 
    const char* title, const char* author, const char* total_time) 
{
    lcd_draw_string(lcd_spi, TRACK_INFO_X, TRACK_TITLE_Y, title, TEXT_COLOR, BACKGROUND_COLOR);
    lcd_draw_string(lcd_spi, TRACK_INFO_X, TRACK_AUTHOR_Y, author, TEXT_COLOR, BACKGROUND_COLOR);
    lcd_draw_rect_dma(lcd_spi, ALBUM_COVER_X, ALBUM_COVER_Y, ALBUM_COVER_SIZE, ALBUM_COVER_SIZE, cover_bitmap);
    lcd_draw_string(lcd_spi, TOTAL_TIME_X, PLAY_TIME_Y, total_time, TEXT_COLOR, BACKGROUND_COLOR);
}

void draw_ui(spi_device_handle_t lcd_spi)
{
    for (int i = 0; i < LCD_WIDTH_PX * LCD_HEIGHT_PX; i++) {
        pixels[i * 2] = 0x07;
        pixels[i * 2 + 1] = 0xE0;
    }

    draw_top_bar(lcd_spi);
    draw_current_time(lcd_spi, "00:00");
    draw_progress_bar(lcd_spi);
    draw_track_info(lcd_spi, pixels, "titlele", "authoro", "00:00");
    draw_battery(lcd_spi);
    draw_stop_icon(lcd_spi);
}
