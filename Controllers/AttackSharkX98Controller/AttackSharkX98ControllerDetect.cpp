/*---------------------------------------------------------*\
| AttackSharkX98ControllerDetect.cpp                        |
|                                                           |
|   Detector for Attack Shark X98 keyboard                  |
|                                                           |
|   kiriewka                                    01 Jan 2027 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <hidapi.h>
#include "DetectionManager.h"
#include "AttackSharkX98Controller.h"
#include "RGBController_AttackSharkX98.h"

#define ATTACKSHARK_X98_VID                     0x1A2C
#define ATTACKSHARK_X98_WIRED_PID               0xA034
#define ATTACKSHARK_X98_DONGLE_PID              0x8FFF
#define ATTACKSHARK_X98_USAGE_PAGE              0xFF02
#define ATTACKSHARK_X98_USAGE                   0x02

DetectedControllers DetectAttackSharkX98Controllers(hid_device_info* info, const std::string& name)
{
    DetectedControllers detected_controllers;
    hid_device*         dev;

    dev = hid_open_path(info->path);

    if(dev)
    {
        AttackSharkX98Controller*     controller     = new AttackSharkX98Controller(dev, info->path, name);
        RGBController_AttackSharkX98* rgb_controller = new RGBController_AttackSharkX98(controller);

        detected_controllers.push_back(rgb_controller);
    }

    return(detected_controllers);
}

REGISTER_HID_DETECTOR_IPU("Attack Shark X98 Keyboard",       DetectAttackSharkX98Controllers, ATTACKSHARK_X98_VID, ATTACKSHARK_X98_WIRED_PID,  0, ATTACKSHARK_X98_USAGE_PAGE, ATTACKSHARK_X98_USAGE);
REGISTER_HID_DETECTOR_IPU("Attack Shark X98 Keyboard (2.4G)", DetectAttackSharkX98Controllers, ATTACKSHARK_X98_VID, ATTACKSHARK_X98_DONGLE_PID, 0, ATTACKSHARK_X98_USAGE_PAGE, ATTACKSHARK_X98_USAGE);
