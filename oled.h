#ifndef OLED_H
#define OLED_H

#include <stdint.h>

// --- basic control ---
void oled_init(void);
void oled_clear(void);
void oled_fill(uint8_t pattern);
void oled_set_cursor_start(void);

// --- low level ---
void oled_draw_byte(uint8_t data);

// --- framebuffer (NEW) ---
void oled_set_pixel(int x, int y);
void oled_clear_buffer(void);
void oled_update(void);
void shift_left(void);
void oled_draw_line(int x0, int y0, int x1, int y1);
void oled_draw_digit(int x, int y, uint8_t digit);
void oled_clear_region(int y_start, int y_end);
#endif