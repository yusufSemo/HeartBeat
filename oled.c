#include "stm32f4xx.h"
#include "oled.h"

#define OLED_ADDR 0x3C
#define OLED_WIDTH 128
#define OLED_HEIGHT 64

uint8_t buffer[OLED_WIDTH * OLED_HEIGHT / 8];  // 1024 bytes

// ---------------- LOW LEVEL I2C ----------------
static int i2c1_start_and_addr7(uint8_t addr7, uint8_t write)
{
    I2C1->CR1 |= I2C_CR1_START;
    while (!(I2C1->SR1 & I2C_SR1_SB));

    uint8_t addr = (addr7 << 1) | (write ? 0 : 1);
    I2C1->DR = addr;

    while (!(I2C1->SR1 & I2C_SR1_ADDR));

    (void)I2C1->SR1;
    (void)I2C1->SR2;

    return 0;
}

static void i2c1_stop(void)
{
    I2C1->CR1 |= I2C_CR1_STOP;
}

// ---------------- OLED CORE ----------------
static void oled_send_command(uint8_t cmd)
{
    i2c1_start_and_addr7(OLED_ADDR, 1);

    while (!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = 0x00;

    while (!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = cmd;

    while (!(I2C1->SR1 & I2C_SR1_BTF));

    i2c1_stop();
}

static void oled_send_data(uint8_t data)
{
    i2c1_start_and_addr7(OLED_ADDR, 1);

    while (!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = 0x40;

    while (!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = data;

    while (!(I2C1->SR1 & I2C_SR1_BTF));

    i2c1_stop();
}

// ---------------- PUBLIC FUNCTIONS ----------------
void oled_init(void)
{
    oled_send_command(0xAE);
    oled_send_command(0xD5); oled_send_command(0x80);
    oled_send_command(0xA8); oled_send_command(0x3F);
    oled_send_command(0xD3); oled_send_command(0x00);
    oled_send_command(0x40);
    oled_send_command(0x8D); oled_send_command(0x14);
    oled_send_command(0x20); oled_send_command(0x00);
    oled_send_command(0xA1);
    oled_send_command(0xC8);
    oled_send_command(0xDA); oled_send_command(0x12);
    oled_send_command(0x81); oled_send_command(0xCF);
    oled_send_command(0xD9); oled_send_command(0xF1);
    oled_send_command(0xDB); oled_send_command(0x40);
    oled_send_command(0xA4);
    oled_send_command(0xA6);
    oled_send_command(0xAF);
}

void oled_set_cursor_start(void)
{
    oled_send_command(0x21);
    oled_send_command(0);
    oled_send_command(127);

    oled_send_command(0x22);
    oled_send_command(0);
    oled_send_command(7);
}

void oled_fill(uint8_t pattern)
{
    oled_set_cursor_start();

    for (int i = 0; i < 1024; i++)
    {
        oled_send_data(pattern);
    }
}

void oled_clear(void)
{
    oled_fill(0x00);
}

void oled_draw_byte(uint8_t data)
{
    oled_send_data(data);
}

void oled_set_pixel(int x, int y)
{
    if (x < 0 || x >= 128 || y < 0 || y >= 64) return;

    int index = x + (y / 8) * 128;
    buffer[index] |= (1 << (y % 8));
}

void oled_clear_buffer(void)
{
    for (int i = 0; i < 1024; i++)
        buffer[i] = 0;
}

void oled_update(void)
{
    oled_set_cursor_start();

    for (int i = 0; i < 1024; i++)
    {
        oled_send_data(buffer[i]);
    }
}

void shift_left(void)
{
    for (int i = 0; i < 1024; i++)
    {
        if ((i + 1) % 128 != 0)
            buffer[i] = buffer[i + 1];
        else
            buffer[i] = 0;
    }
}

void oled_draw_line(int x0, int y0, int x1, int y1)
{
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int sx = (x0 < x1) ? 1 : -1;
    int dy = -((y1 > y0) ? (y1 - y0) : (y0 - y1));
    int sy = (y0 < y1) ? 1 : -1;
    int err = dx + dy;

    while (1)
    {
        oled_set_pixel(x0, y0);

        if (x0 == x1 && y0 == y1) break;

        int e2 = 2 * err;

        if (e2 >= dy)
        {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

void oled_draw_digit(int x, int y, uint8_t digit)
{
    static const uint8_t font[10][5] = {
        {0x3E,0x51,0x49,0x45,0x3E}, // 0
        {0x00,0x42,0x7F,0x40,0x00}, // 1
        {0x42,0x61,0x51,0x49,0x46}, // 2
        {0x21,0x41,0x45,0x4B,0x31}, // 3
        {0x18,0x14,0x12,0x7F,0x10}, // 4
        {0x27,0x45,0x45,0x45,0x39}, // 5
        {0x3C,0x4A,0x49,0x49,0x30}, // 6
        {0x01,0x71,0x09,0x05,0x03}, // 7
        {0x36,0x49,0x49,0x49,0x36}, // 8
        {0x06,0x49,0x49,0x29,0x1E}  // 9
    };

    for (int col = 0; col < 5; col++)
    {
        uint8_t line = font[digit][col];
        for (int row = 0; row < 8; row++)
        {
            if (line & (1 << row))
                oled_set_pixel(x + col, y + row);
        }
    }
}

void oled_clear_region(int y_start, int y_end)
{
    for (int x = 0; x < 128; x++)
    {
        for (int y = y_start; y < y_end; y++)
        {
            int index = x + (y / 8) * 128;
            buffer[index] &= ~(1 << (y % 8));
        }
    }
}