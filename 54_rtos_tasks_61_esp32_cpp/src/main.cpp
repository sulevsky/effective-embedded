#include "led.h"
#include "config.h"
#include "freertos/FreeRTOS.h"

static void task(void *param)
{
    Led *led = static_cast<Led *>(param);
    led->init();
    led->run();
}

extern "C" void app_main(void)
{
    static Led led_red(Config::GPIO::RED_LED_GPIO, Led::State::OFF, 200);
    xTaskCreate(task, "red blink", 4096, &led_red, 5, NULL);
    static Led led_blue(Config::GPIO::BLUE_LED_GPIO, Led::State::OFF, 500);
    xTaskCreate(task, "blue blink", 4096, &led_blue, 5, NULL);
    static Led led_green(Config::GPIO::GREEN_LED_GPIO, Led::State::OFF, 1000);
    xTaskCreate(task, "green blink", 4096, &led_green, 5, NULL);
}
