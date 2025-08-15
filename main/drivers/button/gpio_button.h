#pragma once

#include "interfaces/button/button_interface.h"
#include "esp_err.h"
#include "driver/gpio.h"
#include "sdkconfig.h"

class GPIOButton : public ButtonInterface
{
    public:
        GPIOButton(gpio_num_t gpioPin);
        ~GPIOButton() override;
        void init() override;
        bool isPressed() const override;
        bool getState() const override;
        void setOnPressCallback(void (*callback)()) override;

    private:
        gpio_num_t _gpioPin;
        bool _buttonState;
};


