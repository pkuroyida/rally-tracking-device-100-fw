#pragma once

#include <cstdint>
#include <stdbool.h>

class ButtonInterface
{
public:
    virtual ~ButtonInterface() = default;
    virtual void init() = 0;
    virtual bool isPressed() const = 0;
    virtual bool getState() const = 0;
    virtual void setOnPressCallback(void (*callback)()) = 0;
};