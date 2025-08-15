#include "gpio_button.h"
#include "esp_log.h"

static const char *TAG = "GPIOButton";

GPIOButton::GPIOButton(gpio_num_t _gpioPin)
    : _gpioPin(_gpioPin), _buttonState(false) {}

GPIOButton::~GPIOButton() {
    ESP_LOGI(TAG, "GPIOButton destructor called for GPIO %d", _gpioPin);
}

void GPIOButton::init() {
    gpio_set_direction(_gpioPin, GPIO_MODE_INPUT);
    ESP_LOGI(TAG, "GPIOButton initialized on GPIO %d", _gpioPin);
}

bool GPIOButton::isPressed() const {
    int level = gpio_get_level(_gpioPin);
    return (level == 1); // Assuming active high button
}

bool GPIOButton::getState() const {
    return _buttonState;
}

void GPIOButton::setOnPressCallback(void (*callback)()) {
    if (callback) {
        ESP_LOGI(TAG, "Setting on-press callback for GPIO %d", _gpioPin);
        // Here you would typically set up an interrupt or polling mechanism
        // to call the callback when the button is pressed.
    } else {
        ESP_LOGW(TAG, "Null callback provided for GPIO %d", _gpioPin);
    }
}