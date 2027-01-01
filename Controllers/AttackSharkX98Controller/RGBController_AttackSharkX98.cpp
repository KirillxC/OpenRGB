/*---------------------------------------------------------*\
| RGBController_AttackSharkX98.cpp                          |
|                                                           |
|   RGBController for Attack Shark X98 keyboard             |
|                                                           |
|   kiriewka                                    01 Jan 2027 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
\*---------------------------------------------------------*/

/**------------------------------------------------------------------*\
    @name Attack Shark X98
    @category Keyboard
    @type USB
    @save :white_check_mark:
    @direct :white_check_mark:
    @effects :x:
    @detectors DetectAttackSharkX98Controllers
    @comment Per-key Direct mode over wired USB or 2.4 GHz dongle
\*-------------------------------------------------------------------*/

#include "RGBController_AttackSharkX98.h"
#include "RGBControllerKeyNames.h"

//0xFFFFFFFF indicates an unused entry in matrix
#define NA  0xFFFFFFFF

/*---------------------------------------------------------*\
| Physical keyboard layout.  Values index into led_names[]  |
| and led_slots[].                                          |
\*---------------------------------------------------------*/
static unsigned int matrix_map[ATTACKSHARK_X98_FRAME_ROWS][ATTACKSHARK_X98_FRAME_COLS] =
{
    {   0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  NA },
    {  18,  19,  20,  21,  22,  23,  24,  25,  26,  27,  28,  29,  30,  31,  32,  33,  34,  35,  36 },
    {  37,  38,  39,  40,  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55 },
    {  56,  57,  58,  59,  60,  61,  62,  63,  64,  65,  66,  67,  68,  NA,  69,  70,  71,  72,  NA },
    {  73,  74,  75,  76,  77,  78,  79,  80,  81,  82,  83,  84,  NA,  85,  NA,  86,  87,  88,  89 },
    {  90,  91,  92,  93,  NA,  NA,  NA,  NA,  NA,  94,  95,  96,  97,  98,  99, 100,  NA, 101,  NA }
};

/*---------------------------------------------------------*\
| Hardware slot (0-113) in the 6x19 lighting frame for each |
| LED in OpenRGB LED order.                                 |
\*---------------------------------------------------------*/
static const unsigned int led_slots[ATTACKSHARK_X98_LED_COUNT] =
{
     15,  14,  13,  12,  11,  10,   9,   8,   7,   6,
      5,   4,   3,  45,  31,   2,   1,   0,  16,  17,
     19,  20,  21,  22,  23,  24,  25,  26,  27,  28,
     29,  30,  32,  34,  35,  36,  38,  60,  59,  58,
     57,  55,  54,  53,  52,  51,  50,  49,  48,  47,
     46,  33,  42,  41,  40,  39,  61,  62,  63,  64,
     65,  66,  67,  68,  69,  70,  71,  72,  73,  43,
     74,  76,  77,  95,  93,  92,  91,  90,  89,  88,
     87,  86,  85,  84,  83,  82,  81,  80,  79,  78,
     96,  97,  98,  99, 100, 102, 103, 104, 105, 106,
    107, 108
};

static const char* led_names[ATTACKSHARK_X98_LED_COUNT] =
{
    KEY_EN_ESCAPE,
    KEY_EN_F1,
    KEY_EN_F2,
    KEY_EN_F3,
    KEY_EN_F4,
    KEY_EN_F5,
    KEY_EN_F6,
    KEY_EN_F7,
    KEY_EN_F8,
    KEY_EN_F9,
    KEY_EN_F10,
    KEY_EN_F11,
    KEY_EN_F12,
    KEY_EN_DELETE,
    KEY_EN_INSERT,
    KEY_EN_PRINT_SCREEN,
    KEY_EN_SCROLL_LOCK,
    KEY_EN_PAUSE_BREAK,
    KEY_EN_BACK_TICK,
    KEY_EN_1,
    KEY_EN_2,
    KEY_EN_3,
    KEY_EN_4,
    KEY_EN_5,
    KEY_EN_6,
    KEY_EN_7,
    KEY_EN_8,
    KEY_EN_9,
    KEY_EN_0,
    KEY_EN_MINUS,
    KEY_EN_EQUALS,
    KEY_EN_BACKSPACE,
    KEY_EN_HOME,
    KEY_EN_NUMPAD_LOCK,
    KEY_EN_NUMPAD_DIVIDE,
    KEY_EN_NUMPAD_TIMES,
    KEY_EN_NUMPAD_MINUS,
    KEY_EN_TAB,
    KEY_EN_Q,
    KEY_EN_W,
    KEY_EN_E,
    KEY_EN_R,
    KEY_EN_T,
    KEY_EN_Y,
    KEY_EN_U,
    KEY_EN_I,
    KEY_EN_O,
    KEY_EN_P,
    KEY_EN_LEFT_BRACKET,
    KEY_EN_RIGHT_BRACKET,
    KEY_EN_ANSI_BACK_SLASH,
    KEY_EN_PAGE_UP,
    KEY_EN_NUMPAD_7,
    KEY_EN_NUMPAD_8,
    KEY_EN_NUMPAD_9,
    KEY_EN_NUMPAD_PLUS,
    KEY_EN_CAPS_LOCK,
    KEY_EN_A,
    KEY_EN_S,
    KEY_EN_D,
    KEY_EN_F,
    KEY_EN_G,
    KEY_EN_H,
    KEY_EN_J,
    KEY_EN_K,
    KEY_EN_L,
    KEY_EN_SEMICOLON,
    KEY_EN_QUOTE,
    KEY_EN_ANSI_ENTER,
    KEY_EN_PAGE_DOWN,
    KEY_EN_NUMPAD_4,
    KEY_EN_NUMPAD_5,
    KEY_EN_NUMPAD_6,
    KEY_EN_LEFT_SHIFT,
    KEY_EN_Z,
    KEY_EN_X,
    KEY_EN_C,
    KEY_EN_V,
    KEY_EN_B,
    KEY_EN_N,
    KEY_EN_M,
    KEY_EN_COMMA,
    KEY_EN_PERIOD,
    KEY_EN_FORWARD_SLASH,
    KEY_EN_RIGHT_SHIFT,
    KEY_EN_UP_ARROW,
    KEY_EN_NUMPAD_1,
    KEY_EN_NUMPAD_2,
    KEY_EN_NUMPAD_3,
    KEY_EN_NUMPAD_ENTER,
    KEY_EN_LEFT_CONTROL,
    KEY_EN_LEFT_WINDOWS,
    KEY_EN_LEFT_ALT,
    KEY_EN_SPACE,
    KEY_EN_RIGHT_ALT,
    KEY_EN_RIGHT_FUNCTION,
    KEY_EN_RIGHT_CONTROL,
    KEY_EN_LEFT_ARROW,
    KEY_EN_DOWN_ARROW,
    KEY_EN_RIGHT_ARROW,
    KEY_EN_NUMPAD_0,
    KEY_EN_NUMPAD_PERIOD
};

RGBController_AttackSharkX98::RGBController_AttackSharkX98(AttackSharkX98Controller* controller_ptr)
{
    controller                  = controller_ptr;

    name                        = controller->GetName();
    vendor                      = "Attack Shark";
    type                        = DEVICE_TYPE_KEYBOARD;
    description                 = "Attack Shark X98 Keyboard";
    serial                      = controller->GetSerial();
    location                    = controller->GetLocation();

    mode Direct;
    Direct.name                 = "Direct";
    Direct.value                = 0;
    Direct.flags                = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_BRIGHTNESS | MODE_FLAG_MANUAL_SAVE;
    Direct.color_mode           = MODE_COLORS_PER_LED;
    Direct.brightness_min       = ATTACKSHARK_X98_BRIGHTNESS_MIN;
    Direct.brightness_max       = ATTACKSHARK_X98_BRIGHTNESS_MAX;
    Direct.brightness           = ATTACKSHARK_X98_BRIGHTNESS_MAX;
    modes.push_back(Direct);

    SetupZones();
}

RGBController_AttackSharkX98::~RGBController_AttackSharkX98()
{
    Shutdown();

    delete controller;
}

void RGBController_AttackSharkX98::SetupZones()
{
    zone KB_zone;
    KB_zone.name                = ZONE_EN_KEYBOARD;
    KB_zone.type                = ZONE_TYPE_MATRIX;
    KB_zone.leds_min            = ATTACKSHARK_X98_LED_COUNT;
    KB_zone.leds_max            = ATTACKSHARK_X98_LED_COUNT;
    KB_zone.leds_count          = ATTACKSHARK_X98_LED_COUNT;
    KB_zone.matrix_map.Set(ATTACKSHARK_X98_FRAME_ROWS, ATTACKSHARK_X98_FRAME_COLS, (unsigned int *)&matrix_map);
    zones.push_back(KB_zone);

    leds.clear();
    colors.clear();

    for(unsigned int led_idx = 0; led_idx < ATTACKSHARK_X98_LED_COUNT; led_idx++)
    {
        led new_led;
        new_led.name            = led_names[led_idx];
        new_led.value           = led_slots[led_idx];
        leds.push_back(new_led);
    }

    SetupColors();
}

void RGBController_AttackSharkX98::DeviceUpdateLEDs()
{
    std::vector<RGBColor> slot_colors(ATTACKSHARK_X98_SLOT_COUNT, 0x000000);

    for(unsigned int led_idx = 0; led_idx < ATTACKSHARK_X98_LED_COUNT; led_idx++)
    {
        slot_colors[leds[led_idx].value] = colors[led_idx];
    }

    controller->SetLedsDirect(slot_colors);
}

void RGBController_AttackSharkX98::DeviceUpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_AttackSharkX98::DeviceUpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_AttackSharkX98::DeviceUpdateMode()
{
    controller->SetBrightness((unsigned char)modes[active_mode].brightness);
    DeviceUpdateLEDs();
}

void RGBController_AttackSharkX98::DeviceSaveMode()
{
    controller->SaveToDevice();
}
