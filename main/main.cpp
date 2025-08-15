#include "systems/led/led_system.h"
#include "drivers/gnss/ublox_m8u_driver.h"
#include "drivers/led/led_indicator_driver.h"
#include "rally_tracking_app.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


LedIndicatorDriver ledDriver;
UbloxM8UDriver gnss;

extern "C" void app_main() {
    RallyTrackingApp app(ledDriver, gnss);
    
    app.initLedSystem();
    app.startLocation();

}