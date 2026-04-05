#include "stm32f4xx.h"
#include "oled.h"
#include "i2c.h"

int main(void)
{
    gpio_i2c1_pb8_pb9_init();
    i2c1_init_100k_16mhz();

    oled_init();
    oled_clear_buffer();

    uint8_t pulse_data[] = {
        20,22,25,30,40,55,63,50,35,25,
        20,18,20,22,25,30,45,60,63,48,
        30,22,20,18
    };

    int size = sizeof(pulse_data)/sizeof(pulse_data[0]);
    int index = 0;

    int prev_y = 32;

    int bpm = 70;  // starting value

    while (1)
    {
        shift_left();

        // get current sample
        int raw = pulse_data[index];

        // scale graph to top (0–47)
        int y = raw * 48 / 64;

        // draw smooth line
        oled_draw_line(126, prev_y, 127, y);
        prev_y = y;

        // smooth BPM update (low-pass filter)
        int target_bpm = 60 + (raw / 2);
        bpm = (bpm * 3 + target_bpm) / 4;

        // move to next sample
        index = (index + 1) % size;

        // clear bottom region
        oled_clear_region(48, 64);

        // draw BPM digits
        oled_draw_digit(10, 52, (bpm / 10) % 10);
        oled_draw_digit(20, 52, bpm % 10);

        oled_update();

        // delay
        for (volatile int i = 0; i < 50000; i++);
    }
}