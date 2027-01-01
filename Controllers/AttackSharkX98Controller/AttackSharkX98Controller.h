/*---------------------------------------------------------*\
| AttackSharkX98Controller.h                                |
|                                                           |
|   Driver for Attack Shark X98 keyboard                    |
|                                                           |
|   kiriewka                                    01 Jan 2027 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <hidapi.h>
#include "RGBController.h"

#define ATTACKSHARK_X98_REPORT_SIZE                 64
#define ATTACKSHARK_X98_WRITE_SIZE                  (ATTACKSHARK_X98_REPORT_SIZE + 1)
#define ATTACKSHARK_X98_FRAME_ROWS                  6
#define ATTACKSHARK_X98_FRAME_COLS                  19
#define ATTACKSHARK_X98_SLOT_COUNT                  (ATTACKSHARK_X98_FRAME_ROWS * ATTACKSHARK_X98_FRAME_COLS)
#define ATTACKSHARK_X98_LED_COUNT                   102
#define ATTACKSHARK_X98_BRIGHTNESS_MIN              1
#define ATTACKSHARK_X98_BRIGHTNESS_MAX              5

class AttackSharkX98Controller
{
public:
    AttackSharkX98Controller(hid_device* dev_handle, const char* path, std::string dev_name);
    ~AttackSharkX98Controller();

    std::string     GetLocation();
    std::string     GetName();
    std::string     GetSerial();

    void            SetLedsDirect(const std::vector<RGBColor>& colors);
    void            SetBrightness(unsigned char brightness);
    void            SaveToDevice();

private:
    hid_device*     dev;
    std::string     location;
    std::string     name;
    bool            direct_mode_initialized;
    unsigned char   brightness_level;
};
