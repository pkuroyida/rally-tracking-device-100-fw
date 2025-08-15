#include "rally_tracking_app.h"
#include "sdkconfig.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "time.h"
#include "systems/led/led_system.h"

LedSystem _ledSystem;

RallyTrackingApp::RallyTrackingApp(LedInterface& led, GNSSInterface& gnss) : _ledInterface(led), _gnssInterface(gnss) {}

void RallyTrackingApp::startLocation() {
    ESP_LOGI("RallyTrackingApp", "Starting location tracking");
    _gnssInterface.init();
    //_gnssInterface.setUpdateRate(20);
    _gnssInterface.setLocation(
        [this](const GNSSLocation_data& loc) {
        this->getLocation(loc);
    });

    for (uint8_t i = 0; i < 4; ++i) {
        _ledSystem.off(i);
    }
}

void RallyTrackingApp::getLocation(const GNSSLocation_data& loc) {
    const char* fixTypeStr = "";
    switch (loc.fixType) {
        case 0:
            fixTypeStr = "No Fix";
            _ledSystem.off(0);
            _ledSystem.off(1);
            _ledSystem.off(2);
            _ledSystem.off(3);
            break;
        case 1:
            fixTypeStr = "Dead Reckoning only";
            _ledSystem.on(0);
            break;
        case 2:
            fixTypeStr = "2D-Fix";
            _ledSystem.on(1);
            break;
        case 3:
            fixTypeStr = "3D-Fix";
            _ledSystem.on(2);
            break;
        case 4:
            fixTypeStr = "GNSS + Dead Reckoning";
            _ledSystem.on(3);
            break;
        case 5:
            fixTypeStr = "Time only fix";
            _ledSystem.off(0);
            break;
        default:
            fixTypeStr = "Unknown";
            _ledSystem.off(1);
            break;
    }
    _currentLocation = loc;
    ESP_LOGI("RallyTrackingApp", "Fix : %s,Current location: %7.7f, %7.7f, altitude: %d, speed: %d, GNSSTime: %d, unixTs: %ld", fixTypeStr, _currentLocation.lat * 1e-7, _currentLocation.lon * 1e-7, _currentLocation.alt, _currentLocation.speedKMH, _currentLocation.gnssTime, static_cast<long>(_currentLocation.unixTs));
}

void RallyTrackingApp::initLedSystem() {
    _ledSystem.initDriver();
}