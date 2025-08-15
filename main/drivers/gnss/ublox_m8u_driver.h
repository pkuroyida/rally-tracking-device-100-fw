#pragma once
#include <stdint.h>
#include <functional>
#include "interfaces/gnss/gnss_interface.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "interfaces/gnss/ubx_nav_pvt.h"
#include <time.h>
#include "ubx_parser.h"

// struct UbxFrame {
//     uint8_t msgClass;
//     uint8_t msgId;
//     uint16_t payloadLen;
//     const uint8_t* payload;
// };

class UbloxM8UDriver : public GNSSInterface {
public:
    void init() override;
    void setUpdateRate(uint16_t hz) override; // 1Hz, 10Hz, dst
    void setLocation(std::function<void(const GNSSLocation_data&)> callback);
    void startTrackingTask();
private:
    std::function<void(const UbxNavPvt&)> navPvtCallback;
    std::function<void(const GNSSLocation_data&)> locationCallback;

    uint8_t rxBuffer[512];

    UbxParser ubxParser;

    static void startReceiveDataTask(void* arg);

    void sendUBX(const uint8_t* msg, size_t len);

    bool detectedNMEA = false;
    bool detectedUBX  = false;

    void handleUbxFrame(const UbxFrame& frame);
    void processUbxData(const uint8_t* data, size_t length);

    void parseUbxNavPvt(const uint8_t* payload, size_t length);

    time_t gnssTimeToUnix(uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t min, uint8_t sec) {
        struct tm t;
        t.tm_year = year - 1900;
        t.tm_mon = month - 1;
        t.tm_mday = day;
        t.tm_hour = hour;
        t.tm_min = min;
        t.tm_sec = sec;
        t.tm_isdst = 0;
        return mktime(&t);
    }
};