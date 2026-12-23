/* C++ GPIO component sample for the onboard LED and BOOT button. */

#include <cstdint>

#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(gpio_smoke_test, CONFIG_LOG_DEFAULT_LEVEL);

#define LED_NODE DT_ALIAS(led0)
#define BUTTON_NODE DT_ALIAS(sw0)

#if !DT_NODE_HAS_STATUS(LED_NODE, okay)
#error "The selected board does not define an enabled led0 devicetree alias"
#endif

#if !DT_NODE_HAS_STATUS(BUTTON_NODE, okay)
#error "The selected board does not define an enabled sw0 devicetree alias"
#endif

namespace gpio_smoke_test {

namespace {

constexpr std::int64_t kLedToggleIntervalMs = 500;
constexpr std::int64_t kButtonPollIntervalMs = 20;
constexpr std::int64_t kHeartbeatIntervalMs = 10000;

const gpio_dt_spec kLedSpec = GPIO_DT_SPEC_GET(LED_NODE, gpios);
const gpio_dt_spec kButtonSpec = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);

} /* namespace */

class GpioOutput {
public:
    explicit GpioOutput(const gpio_dt_spec &spec) : spec_(spec) {}

    [[nodiscard]] int initialize() const
    {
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
    explicit GpioInput(const gpio_dt_spec &spec) : spec_(spec) {}

    [[nodiscard]] int initialize() const
    {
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

        active = value != 0;
        return 0;
    }

private:
    gpio_dt_spec spec_;
};

class GpioSmokeTest {
public:
    GpioSmokeTest(const gpio_dt_spec &led_spec, const gpio_dt_spec &button_spec)
        : status_led_(led_spec), boot_button_(button_spec)
    {
    }

    [[nodiscard]] int run()
    {
        int ret = status_led_.initialize();
        if (ret < 0) {
            LOG_ERR("Failed to initialize status LED: %d", ret);
            return ret;
        }

        ret = boot_button_.initialize();
        if (ret < 0) {
            LOG_ERR("Failed to initialize BOOT button: %d", ret);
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

        LOG_INF("C++ GPIO component sample started");
        LOG_INF("LED0 blink and SW0 button polling are enabled");

        while (true) {
            ret = update();
            if (ret < 0) {
                return ret;
            }
            k_sleep(K_MSEC(kButtonPollIntervalMs));
        }
    }

private:
    [[nodiscard]] int update()
    {
        const std::int64_t now = k_uptime_get();
        if ((now - last_led_toggle_) >= kLedToggleIntervalMs) {
            const int ret = status_led_.toggle();
            if (ret < 0) {
                LOG_ERR("Failed to toggle status LED: %d", ret);
                return ret;
            }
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

} /* namespace gpio_smoke_test */

int main()
{
    gpio_smoke_test::GpioSmokeTest application(
        gpio_smoke_test::kLedSpec, gpio_smoke_test::kButtonSpec);
    return application.run();
}
