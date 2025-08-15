#pragma once
#include "interfaces/gnss/gnss_interface.h"
#include "interfaces/led/led_interface.h"
#include "systems/led/led_system.h"

class RallyTrackingApp {
public:
    RallyTrackingApp(LedInterface& led, GNSSInterface& gnss);
    void runLed();
    void startLocation();
    void getLocation(const GNSSLocation_data& loc);
    void initLedSystem();

private:
    LedInterface& _ledInterface;
    GNSSInterface& _gnssInterface;
    GNSSLocation_data _currentLocation;
};