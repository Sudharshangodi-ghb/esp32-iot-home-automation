/*
 * ESP32 Home Automation
 *
 * Initial DOIT ESP32 DevKit V1 board smoke test:
 * - UART log output
 * - Onboard LED blink through the board's led0 devicetree alias
 * - BOOT button polling through the board's sw0 devicetree alias
 *
 * External sensor and relay pins are intentionally not configured here.
 */

#include <errno.h>
#include <stdbool.h>
#include <stdint.h>

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(home_automation, LOG_LEVEL_INF);

#define LED_NODE DT_ALIAS(led0)
#define BUTTON_NODE DT_ALIAS(sw0)

#if !DT_NODE_HAS_STATUS(LED_NODE, okay)
#error "The selected board does not define an enabled led0 devicetree alias"
#endif

#if !DT_NODE_HAS_STATUS(BUTTON_NODE, okay)
#error "The selected board does not define an enabled sw0 devicetree alias"
#endif

#define LED_TOGGLE_INTERVAL_MS 500
#define BUTTON_POLL_INTERVAL_MS 20
#define HEARTBEAT_INTERVAL_MS 10000

static const struct gpio_dt_spec status_led =
    GPIO_DT_SPEC_GET(LED_NODE, gpios);

static const struct gpio_dt_spec boot_button =
    GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);

int main(void)
{
    int ret;
    int button_state;
    int previous_button_state;
    int64_t now;
    int64_t last_led_toggle;
    int64_t last_heartbeat;

    if (!gpio_is_ready_dt(&status_led)) {
        LOG_ERR("Status LED GPIO device is not ready");
        return -ENODEV;
    }

    if (!gpio_is_ready_dt(&boot_button)) {
        LOG_ERR("BOOT button GPIO device is not ready");
        return -ENODEV;
    }

    ret = gpio_pin_configure_dt(&status_led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        LOG_ERR("Failed to configure status LED: %d", ret);
        return ret;
    }

    ret = gpio_pin_configure_dt(&boot_button, GPIO_INPUT);
    if (ret < 0) {
        LOG_ERR("Failed to configure BOOT button: %d", ret);
        return ret;
    }

    previous_button_state = gpio_pin_get_dt(&boot_button);
    if (previous_button_state < 0) {
        LOG_ERR("Failed to read BOOT button: %d", previous_button_state);
        return previous_button_state;
    }

    now = k_uptime_get();
    last_led_toggle = now;
    last_heartbeat = now;

    LOG_INF("ESP32 Home Automation board smoke test started");
    LOG_INF("LED0 blink and SW0 button polling are enabled");

    while (true) {
        now = k_uptime_get();

        if ((now - last_led_toggle) >= LED_TOGGLE_INTERVAL_MS) {
            ret = gpio_pin_toggle_dt(&status_led);
            if (ret < 0) {
                LOG_ERR("Failed to toggle status LED: %d", ret);
                return ret;
            }
            last_led_toggle = now;
        }

        button_state = gpio_pin_get_dt(&boot_button);
        if (button_state < 0) {
            LOG_WRN("Failed to read BOOT button: %d", button_state);
        } else if (button_state != previous_button_state) {
            LOG_INF("BOOT button %s",
                    button_state ? "pressed" : "released");
            previous_button_state = button_state;
        }

        if ((now - last_heartbeat) >= HEARTBEAT_INTERVAL_MS) {
            LOG_INF("System heartbeat");
            last_heartbeat = now;
        }

        k_sleep(K_MSEC(BUTTON_POLL_INTERVAL_MS));
    }

    return 0;
}
