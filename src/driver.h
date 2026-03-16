#ifndef __FESTINO_DRIVER_H__
#define __FESTINO_DRIVER_H__
#pragma once

#include "hal.h"
using namespace minibot;

namespace festino::driver{

void init();
bool mv(const float& dist, const float& angle, float& dx, float& dy, float& dt);
DistSenReadPtr readDistance();

} // end namespace

#endif // __FESTINO_DRIVER_H__
