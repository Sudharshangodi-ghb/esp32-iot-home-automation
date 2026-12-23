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

#include <cstdint>

#include <errno.h>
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

namespace home_automation {

/* The loop services GPIO state frequently while keeping the LED and log
 * intervals independent.
 */
constexpr std::int64_t kLedToggleIntervalMs = 500;
constexpr std::int64_t kButtonPollIntervalMs = 20;
constexpr std::int64_t kHeartbeatIntervalMs = 10000;

/* These specs bind the C++ wrappers to the board's devicetree aliases. */
const gpio_dt_spec kStatusLedSpec = GPIO_DT_SPEC_GET(LED_NODE, gpios);
const gpio_dt_spec kBootButtonSpec = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);

/* Thin adapters keep Zephyr's C driver API at the hardware boundary. */
class GpioOutput {
public:
    /* Store a devicetree-backed GPIO specification for this output. */
    explicit GpioOutput(const gpio_dt_spec &spec) : spec_(spec) {}

    [[nodiscard]] int initialize() const
    {
        /* Check the GPIO device before changing its pin configuration. */
        if (!gpio_is_ready_dt(&spec_)) {
            return -ENODEV;
        }

        return gpio_pin_configure_dt(&spec_, GPIO_OUTPUT_INACTIVE);
    }

    [[nodiscard]] int toggle() const
    {
        return gpio_pin_toggle_dt(&spec_);
    }

private:
    gpio_dt_spec spec_;
};

class GpioInput {
public:
    /* Store a devicetree-backed GPIO specification for this input. */
    explicit GpioInput(const gpio_dt_spec &spec) : spec_(spec) {}

    [[nodiscard]] int initialize() const
    {
        /* Configure the BOOT button as a normal digital input. */
        if (!gpio_is_ready_dt(&spec_)) {
            return -ENODEV;
        }

        return gpio_pin_configure_dt(&spec_, GPIO_INPUT);
    }

    [[nodiscard]] int read(bool &active) const
    {
        const int value = gpio_pin_get_dt(&spec_);
        if (value < 0) {
            return value;
        }

        /* gpio_pin_get_dt() applies devicetree polarity, so active is true
         * when an active-low BOOT button is pressed.
         */
        active = value != 0;
        return 0;
    }

private:
    gpio_dt_spec spec_;
};

class BoardSmokeTest {
public:
    BoardSmokeTest(const gpio_dt_spec &led_spec,
                   const gpio_dt_spec &button_spec)
        : status_led_(led_spec), boot_button_(button_spec)
    {
    }

    [[nodiscard]] int run()
    {
        /* Initialize hardware before entering the periodic service loop. */
        int ret = status_led_.initialize();
        if (ret < 0) {
            LOG_ERR("Failed to configure status LED: %d", ret);
            return ret;
        }

        ret = boot_button_.initialize();
        if (ret < 0) {
            LOG_ERR("Failed to configure BOOT button: %d", ret);
            return ret;
        }

        ret = boot_button_.read(previous_button_active_);
        if (ret < 0) {
            LOG_ERR("Failed to read BOOT button: %d", ret);
            return ret;
        }

        const std::int64_t now = k_uptime_get();
        last_led_toggle_ = now;
        last_heartbeat_ = now;

        LOG_INF("ESP32 Home Automation board smoke test started");
        LOG_INF("LED0 blink and SW0 button polling are enabled");

        while (true) {
            ret = update();
            if (ret < 0) {
                return ret;
            }

            /* Yield between polls so this thread does not busy-wait. */
            k_sleep(K_MSEC(kButtonPollIntervalMs));
        }
    }

private:
    [[nodiscard]] int update()
    {
        const std::int64_t now = k_uptime_get();

        /* Toggle the status LED only after its configured interval expires. */
        if ((now - last_led_toggle_) >= kLedToggleIntervalMs) {
            const int ret = status_led_.toggle();
            if (ret < 0) {
                LOG_ERR("Failed to toggle status LED: %d", ret);
                return ret;
            }

            /* Advance the deadline only after a successful hardware update. */
            last_led_toggle_ = now;
        }

        bool button_active = false;
        const int button_ret = boot_button_.read(button_active);
        if (button_ret < 0) {
            LOG_WRN("Failed to read BOOT button: %d", button_ret);
        } else if (button_active != previous_button_active_) {
            LOG_INF("BOOT button %s",
                    button_active ? "pressed" : "released");
            previous_button_active_ = button_active;
        }

        if ((now - last_heartbeat_) >= kHeartbeatIntervalMs) {
            LOG_INF("System heartbeat");
            last_heartbeat_ = now;
        }

        return 0;
    }

    GpioOutput status_led_;
    GpioInput boot_button_;
    bool previous_button_active_ = false;
    std::int64_t last_led_toggle_ = 0;
    std::int64_t last_heartbeat_ = 0;
};

} /* namespace home_automation */

int main()
{
    /* Keep application state on the main thread's stack; no dynamic
     * allocation is needed for this bring-up sample.
     */
    home_automation::BoardSmokeTest application(
        home_automation::kStatusLedSpec,
        home_automation::kBootButtonSpec);
    return application.run();
}
