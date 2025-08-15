#pragma once
#include <stdint.h>
#include <cstdint>
#include <functional>
#include "interfaces/gnss/ubx_nav_pvt.h"
#include "time.h"

struct GNSSLocation_data
{
    int32_t lat;      // Latitude in degrees * 1e-7
    int32_t lon;      // Longitude in degrees * 1e-7
    int32_t alt;      // Altitude in meters * 1e-3
    int32_t hAcc;     // Horizontal accuracy in meters
    time_t unixTs;     // Unix timestamp
    int32_t speedKMH;  // Speed in km/h
    int32_t fixType;    // GNSS fix type (0 = no fix, 1 = dead reckoning only, 2 = 2D, 3 = 3D)
    int32_t gnssTime;  // GNSS time in seconds since epoch
};

class GNSSInterface {
public:
    virtual ~GNSSInterface() = default;

    virtual void init() = 0;
    virtual void setUpdateRate(uint16_t hz) = 0; // 1Hz, 10Hz, etc.
    virtual void setLocation(std::function<void(const GNSSLocation_data&)>) = 0;

};