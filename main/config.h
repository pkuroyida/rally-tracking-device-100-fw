#pragma once

#include "sdkconfig.h"

#define GNSS_UART_PORT UART_NUM_2
#define GNSS_UART_TX  12   // ESP32 TX ke RXD GNSS
#define GNSS_UART_RX  13   // ESP32 RX ke TXD GNSS
#define GNSS_UART_BAUD 115200

#define LED1_PIN 16
#define LED2_PIN 17
#define LED3_PIN 18
#define LED4_PIN 21

#ifndef CONFIG_GPIO_BUTTON_1
#define CONFIG_GPIO_BUTTON_1  (GPIO_NUM_0) // Default GPIO pin for button 1
// This value can be overridden by defining CONFIG_GPIO_BUTTON_1 in sdkconfig.h or build configuration.
#endif
