#include "ublox_m8u_driver.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <cstdint>
#include "config.h"
#include "driver/uart.h"
#include <time.h>
#include "ubx_parser.h"

static const char* TAG = "UbloxM8UDriver";

GNSSLocation_data gnssDataTemp;

void UbloxM8UDriver::init() {
    ESP_LOGI(TAG, "UbloxM8UDriver initialization started");
    uart_config_t uart_config = {
        .baud_rate = GNSS_UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .rx_flow_ctrl_thresh = 122,
        .source_clk = UART_SCLK_APB,
        .flags = {
            .allow_pd = 0, // Allow power domain to be powered off in sleep mode
            .backup_before_sleep = 0 // Deprecated, same as allow_pd
        }
    };
    
    ESP_ERROR_CHECK(uart_param_config(GNSS_UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(GNSS_UART_PORT, GNSS_UART_TX, GNSS_UART_RX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    ESP_ERROR_CHECK(uart_driver_install(GNSS_UART_PORT, sizeof(rxBuffer), 0, 0, NULL, 0));

    ESP_LOGI(TAG, "UbloxM8UDriver initialized (UART port %d, TX %d, RX %d, baudrate %d)",
             GNSS_UART_PORT, GNSS_UART_TX, GNSS_UART_RX, GNSS_UART_BAUD);
    
    this->startTrackingTask();
}

void UbloxM8UDriver::setLocation(std::function<void(const GNSSLocation_data&)> callback) {
    locationCallback = callback;
}

void UbloxM8UDriver::setUpdateRate(uint16_t hz) {
    // rate = 1000 ms / hz (ex: 1Hz = 1000ms, 10Hz = 100ms)
    uint16_t measRate = 1000 / hz; // in ms
    uint16_t navRate = 1;          // cycles
    uint16_t timeRef = 0;          // 0 = UTC, 1 = GPS

    // UBX-CFG-RATE message (see UBlox protocol specification)
    uint8_t msg[] = {
        0xB5, 0x62,          // UBX header
        0x06, 0x08,          // Class, ID (CFG-RATE)
        0x06, 0x00,          // Length
        uint8_t(measRate & 0xFF), uint8_t((measRate >> 8) & 0xFF), // measRate (LSB, MSB)
        uint8_t(navRate & 0xFF), uint8_t((navRate >> 8) & 0xFF),   // navRate (LSB, MSB)
        uint8_t(timeRef & 0xFF), uint8_t((timeRef >> 8) & 0xFF)    // timeRef (LSB, MSB)
    };

    // calc checksum
    uint8_t ckA = 0, ckB = 0;
    for (int i = 2; i < 12; ++i) {
        ckA += msg[i];
        ckB += ckA;
    }

    // checksum
    uint8_t ubxMsg[14];
    memcpy(ubxMsg, msg, 12);
    ubxMsg[12] = ckA;
    ubxMsg[13] = ckB;

    sendUBX(ubxMsg, sizeof(ubxMsg));
    ESP_LOGI("DriverFlash", "setUpdateRate complete!");
}

void UbloxM8UDriver::sendUBX(const uint8_t* msg, size_t len) {
    if (len < 2 || msg[0] != 0xB5 || msg[1] != 0x62) {
        ESP_LOGE(TAG, "Invalid UBX message");
        return;
    }

    uart_write_bytes(GNSS_UART_PORT, reinterpret_cast<const char*>(msg), len);
    ESP_LOGI(TAG, "Sent UBX message of length %zu", len);
}

void UbloxM8UDriver::startTrackingTask(){
    ESP_LOGI(TAG, "Create GNSS data receive task");
    xTaskCreate(startReceiveDataTask, "receive_data_task", 4096, this, 10, NULL);
}

void UbloxM8UDriver::startReceiveDataTask(void* arg) {
    UbloxM8UDriver* driver = static_cast<UbloxM8UDriver*>(arg);
    ESP_LOGI(TAG, "Starting GNSS data receive task");
    
    for (;;) {
        int len = uart_read_bytes(GNSS_UART_PORT, driver->rxBuffer,
                                  sizeof(driver->rxBuffer),
                                  10 / portTICK_PERIOD_MS);
        if (len > 0) {
            driver->processUbxData(driver->rxBuffer, len);
        }
        taskYIELD(); // biar nggak ngunci task lain
    }
    
}

void UbloxM8UDriver::processUbxData(const uint8_t* data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        UbxParseResult result = ubxParser.feed(data[i]);
        if (result == UbxParseResult::COMPLETE) {
            
            UbxFrame frame;
            if (ubxParser.getFrame(frame)) {
                handleUbxFrame(frame);
            }
        }
    }
}

void UbloxM8UDriver::handleUbxFrame(const UbxFrame& frame) {
    // Contoh: hanya proses NAV-PVT (Class=0x01, ID=0x07)
    if (frame.msgClass == 0x01 && frame.msgId == 0x07) {
        parseUbxNavPvt(frame.payload, frame.payloadLen);
    }
}

void UbloxM8UDriver::parseUbxNavPvt(const uint8_t* payload, size_t length) {
    if (length < sizeof(UbxNavPvt)) {
        ESP_LOGW(TAG, "NAV-PVT payload too short: %zu bytes", length);
        return;
    }

    UbxNavPvt navPvt;
    memcpy(&navPvt, payload, sizeof(UbxNavPvt));

    if (locationCallback) {
        GNSSLocation_data loc;
        loc.lat = navPvt.lat;
        loc.lon = navPvt.lon;
        loc.alt = navPvt.height / 1000.0f; // Convert mm to m
        loc.hAcc = navPvt.hAcc;
        loc.speedKMH = static_cast<uint8_t>(navPvt.gSpeed * 0.036f); // cm/s to km/h
        loc.gnssTime = navPvt.iTOW / 1000; // ms to seconds
        loc.fixType = navPvt.fixType;

        if (navPvt.year >= 2000 && navPvt.month >= 1 && navPvt.month <= 12 && 
            navPvt.day >= 1 && navPvt.day <= 31) {
            loc.unixTs = gnssTimeToUnix(navPvt.year, navPvt.month, 
                                        navPvt.day, navPvt.hour, 
                                        navPvt.min, navPvt.sec);
        } else {
            loc.unixTs = 0; // Invalid date
        }

        locationCallback(loc);
    }
}