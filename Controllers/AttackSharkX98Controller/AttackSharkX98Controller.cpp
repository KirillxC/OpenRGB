/*---------------------------------------------------------*\
| AttackSharkX98Controller.cpp                              |
|                                                           |
|   Driver for Attack Shark X98 keyboard                    |
|                                                           |
|   kiriewka                                    01 Jan 2027 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

#include <chrono>
#include <thread>
#include "AttackSharkX98Controller.h"
#include "LogManager.h"
#include "StringUtils.h"

using namespace std::chrono_literals;

/*---------------------------------------------------------*\
| Report format (64 bytes, no Report ID items):             |
|   0-3    Header AA 55 CC 33                               |
|   4      Command                                          |
|   5-63   Command data                                     |
| hid_write() takes an extra leading 0x00 Report ID byte    |
| because the report is unnumbered.                         |
\*---------------------------------------------------------*/
#define ATTACKSHARK_X98_HEADER_0                    0xAA
#define ATTACKSHARK_X98_HEADER_1                    0x55
#define ATTACKSHARK_X98_HEADER_2                    0xCC
#define ATTACKSHARK_X98_HEADER_3                    0x33
#define ATTACKSHARK_X98_CMD_QUERY                   0x0E
#define ATTACKSHARK_X98_CMD_SET_MODE                0x07
#define ATTACKSHARK_X98_CMD_APPLY                   0x0B
#define ATTACKSHARK_X98_CMD_SAVE                    0x0A
#define ATTACKSHARK_X98_CMD_DIRECT_FRAME            0xF6

/*---------------------------------------------------------*\
| Send a single command report                              |
\*---------------------------------------------------------*/
static void X98SendCommand(hid_device* dev, unsigned char command, const unsigned char* data, unsigned int data_size)
{
    unsigned char packet[ATTACKSHARK_X98_WRITE_SIZE] = { 0x00 };

    if(data_size > (ATTACKSHARK_X98_REPORT_SIZE - 5))
    {
        return;
    }

    /*-----------------------------------------------------*\
    | Byte 0 is the hidapi Report ID (0 for unnumbered      |
    | reports), the 64-byte report starts at byte 1.        |
    \*-----------------------------------------------------*/
    packet[1]   = ATTACKSHARK_X98_HEADER_0;
    packet[2]   = ATTACKSHARK_X98_HEADER_1;
    packet[3]   = ATTACKSHARK_X98_HEADER_2;
    packet[4]   = ATTACKSHARK_X98_HEADER_3;
    packet[5]   = command;

    for(unsigned int data_idx = 0; data_idx < data_size; data_idx++)
    {
        packet[6 + data_idx] = data[data_idx];
    }

    if(hid_write(dev, packet, sizeof(packet)) < 0)
    {
        LOG_DEBUG("[Attack Shark X98] hid_write failed: %ls", hid_error(dev));
    }
}

AttackSharkX98Controller::AttackSharkX98Controller(hid_device* dev_handle, const char* path, std::string dev_name)
{
    dev                     = dev_handle;
    location                = path;
    name                    = dev_name;
    direct_mode_initialized = false;
    brightness_level        = ATTACKSHARK_X98_BRIGHTNESS_MAX;
}

AttackSharkX98Controller::~AttackSharkX98Controller()
{
    hid_close(dev);
}

std::string AttackSharkX98Controller::GetLocation()
{
    return("HID: " + location);
}

std::string AttackSharkX98Controller::GetName()
{
    return(name);
}

std::string AttackSharkX98Controller::GetSerial()
{
    wchar_t serial_string[128];
    int ret = hid_get_serial_number_string(dev, serial_string, 128);

    if(ret != 0)
    {
        return("");
    }

    return(StringUtils::wstring_to_string(serial_string));
}

void AttackSharkX98Controller::SetLedsDirect(const std::vector<RGBColor>& colors)
{
    /*---------------------------------------------------------*\
    | Enter per-key direct mode.  This sequence is captured     |
    | from the official software and only changes the active    |
    | lighting mode in RAM; the stored profile is not written   |
    | until SaveToDevice() is explicitly requested.             |
    \*---------------------------------------------------------*/
    if(!direct_mode_initialized)
    {
        static const unsigned char query_payload[] = { 0x61, 0x03 };
        static const unsigned char mode_payload[]  = { 0x17, 0x04, 0x03, 0x00, 0x00, 0x00, 0x07 };

        X98SendCommand(dev, ATTACKSHARK_X98_CMD_QUERY, NULL, 0);
        std::this_thread::sleep_for(3ms);
        X98SendCommand(dev, ATTACKSHARK_X98_CMD_QUERY, query_payload, sizeof(query_payload));
        std::this_thread::sleep_for(3ms);
        X98SendCommand(dev, ATTACKSHARK_X98_CMD_SET_MODE, mode_payload, sizeof(mode_payload));
        std::this_thread::sleep_for(2ms);
        X98SendCommand(dev, ATTACKSHARK_X98_CMD_APPLY, NULL, 0);
        std::this_thread::sleep_for(12ms);

        direct_mode_initialized = true;
    }

    /*---------------------------------------------------------*\
    | Send one frame, one report per row of the 6x19 lighting   |
    | matrix.  Colors are indexed by hardware slot.             |
    \*---------------------------------------------------------*/
    for(unsigned int row = 0; row < ATTACKSHARK_X98_FRAME_ROWS; row++)
    {
        unsigned char frame_data[ATTACKSHARK_X98_FRAME_COLS * 3];

        for(unsigned int col = 0; col < ATTACKSHARK_X98_FRAME_COLS; col++)
        {
            unsigned int slot  = (row * ATTACKSHARK_X98_FRAME_COLS) + col;
            RGBColor     color = (slot < (unsigned int)colors.size()) ? colors[slot] : 0x000000;

            unsigned char red   = RGBGetRValue(color);
            unsigned char green = RGBGetGValue(color);
            unsigned char blue  = RGBGetBValue(color);

            if(brightness_level < ATTACKSHARK_X98_BRIGHTNESS_MAX)
            {
                red   = (unsigned char)((red   * brightness_level) / ATTACKSHARK_X98_BRIGHTNESS_MAX);
                green = (unsigned char)((green * brightness_level) / ATTACKSHARK_X98_BRIGHTNESS_MAX);
                blue  = (unsigned char)((blue  * brightness_level) / ATTACKSHARK_X98_BRIGHTNESS_MAX);
            }

            frame_data[(col * 3) + 0] = red;
            frame_data[(col * 3) + 1] = green;
            frame_data[(col * 3) + 2] = blue;
        }

        X98SendCommand(dev, (unsigned char)(ATTACKSHARK_X98_CMD_DIRECT_FRAME + row), frame_data, sizeof(frame_data));
    }
}

void AttackSharkX98Controller::SetBrightness(unsigned char brightness)
{
    /*---------------------------------------------------------*\
    | Brightness is applied in software when building the       |
    | frame.  The hardware mode command changes the active      |
    | mode out of direct mode, so it is not used here.          |
    \*---------------------------------------------------------*/
    if(brightness < ATTACKSHARK_X98_BRIGHTNESS_MIN)
    {
        brightness = ATTACKSHARK_X98_BRIGHTNESS_MIN;
    }
    else if(brightness > ATTACKSHARK_X98_BRIGHTNESS_MAX)
    {
        brightness = ATTACKSHARK_X98_BRIGHTNESS_MAX;
    }

    brightness_level = brightness;
}

void AttackSharkX98Controller::SaveToDevice()
{
    X98SendCommand(dev, ATTACKSHARK_X98_CMD_SAVE, NULL, 0);
}
