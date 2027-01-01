/*---------------------------------------------------------*\
| RGBController_AttackSharkX98.h                            |
|                                                           |
|   RGBController for Attack Shark X98 keyboard             |
|                                                           |
|   kiriewka                                    01 Jan 2027 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <vector>
#include "RGBController.h"
#include "AttackSharkX98Controller.h"

class RGBController_AttackSharkX98 : public RGBController
{
public:
    RGBController_AttackSharkX98(AttackSharkX98Controller* controller_ptr);
    ~RGBController_AttackSharkX98();

    void    SetupZones();

    void    DeviceUpdateLEDs();
    void    DeviceUpdateZoneLEDs(int zone);
    void    DeviceUpdateSingleLED(int led);

    void    DeviceUpdateMode();
    void    DeviceSaveMode();

private:
    AttackSharkX98Controller* controller;
};
