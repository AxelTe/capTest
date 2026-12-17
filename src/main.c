#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/touch_pad.h"
#include "esp_err.h"

void app_main(void)
{
    // 1. Initialize the touch pad peripheral
    ESP_ERROR_CHECK(touch_pad_init());

    // 2. Set reference voltage (high = 2.7V, low = 0.5V, attenuation = 1.0V)
    touch_pad_set_voltage(TOUCH_HVOLT_2V7, TOUCH_LVOLT_0V5, TOUCH_HVOLT_ATTEN_0V5);

    // 3. Configure the touch pins you want to test (e.g., GPIO 4 and GPIO 32)
    touch_pad_config(TOUCH_PAD_NUM0, 0); // GPIO 4
    touch_pad_config(TOUCH_PAD_NUM9, 0); // GPIO 32
    touch_pad_config(TOUCH_PAD_NUM8, 0); // GPIO 33
    touch_pad_config(TOUCH_PAD_NUM7, 0); // GPIO 27
    touch_pad_config(TOUCH_PAD_NUM6, 0); // GPIO 14

    // 4. Start the software filter (10 ms sampling period) for stable readings
    touch_pad_filter_start(10);

    uint16_t raw_val0, filt_val0;
    uint16_t raw_val9, filt_val9;
    uint16_t raw_val8, filt_val8;
    uint16_t raw_val7, filt_val7;
    uint16_t raw_val6, filt_val6;

    printf("Touch test started. Touch GPIO 4 or GPIO 32 with your finger...\n");

    while (1) {
        // Read both raw and filtered values
        touch_pad_read_raw_data(TOUCH_PAD_NUM0, &raw_val0);
        touch_pad_read_filtered(TOUCH_PAD_NUM0, &filt_val0);

        touch_pad_read_raw_data(TOUCH_PAD_NUM9, &raw_val9);
        touch_pad_read_filtered(TOUCH_PAD_NUM9, &filt_val9);

        touch_pad_read_raw_data(TOUCH_PAD_NUM8, &raw_val8);
        touch_pad_read_filtered(TOUCH_PAD_NUM8, &filt_val8);

        touch_pad_read_raw_data(TOUCH_PAD_NUM7, &raw_val7);
        touch_pad_read_filtered(TOUCH_PAD_NUM7, &filt_val7);

        touch_pad_read_raw_data(TOUCH_PAD_NUM6, &raw_val6);
        touch_pad_read_filtered(TOUCH_PAD_NUM6, &filt_val6);

        printf(">Touch0Raw:%u\n", raw_val0);
        printf(">Touch9Raw:%u\n", raw_val9);
        printf(">Touch8Raw:%u\n", raw_val8);
        printf(">Touch7Raw:%u\n", raw_val7);
        printf(">Touch6Raw:%u\n", raw_val6);
        
#if 0
        printf(">Touch0Filt:%u\n", filt_val0);
        printf(">Touch9Filt:%u\n", filt_val9);
        printf(">Touch8Filt:%u\n", filt_val8);
        printf(">Touch7Filt:%u\n", filt_val7);
#endif
        vTaskDelay(pdMS_TO_TICKS(50));

    }
}