/*********************************************************************
 Adafruit invests time and resources providing this open source code,
 please support Adafruit and open-source hardware by purchasing
 products from Adafruit!

 MIT license, check LICENSE for more information
 Copyright (c) 2019 Ha Thach for Adafruit Industries
 All text above, and the splash screen below must be included in
 any redistribution
*********************************************************************/

#include "Adafruit_TinyUSB.h"

bool lockhid = false;
bool lockcons = false;
bool encLock = false;
int num = 0;

enum { RID_KEYBOARD = 1, RID_CONSUMER_CONTROL };

uint8_t const desc_hid_report[] = { TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(RID_KEYBOARD)),TUD_HID_REPORT_DESC_CONSUMER(HID_REPORT_ID(RID_CONSUMER_CONTROL)) };

Adafruit_USBD_HID usb_hid;

uint8_t keycode[6] = { 0 };
int consumercode = 0;
void setup() {
    if (!TinyUSBDevice.isInitialized()) TinyUSBDevice.begin(0);

    Serial.begin(115200);

    usb_hid.setPollInterval(2);
    usb_hid.setReportDescriptor(desc_hid_report, sizeof(desc_hid_report));
    usb_hid.setStringDescriptor("TinyUSB HID Composite");
    usb_hid.begin();

    if (TinyUSBDevice.mounted())
    {
        TinyUSBDevice.detach();
        delay(10);
        TinyUSBDevice.attach();
    }

    pinMode(0, INPUT_PULLUP);
    pinMode(1, INPUT_PULLUP);
    pinMode(2, INPUT_PULLUP);
    pinMode(3, INPUT_PULLDOWN);
    pinMode(4, INPUT_PULLDOWN);
    pinMode(5, INPUT_PULLDOWN);

    pinMode(8, INPUT_PULLUP);
    pinMode(9, INPUT_PULLUP);
    pinMode(10, INPUT_PULLUP);

}

void loop()
{
    #ifdef TINYUSB_NEED_POLLING_TASK
    // Manual call tud_task since it isn't called by Core's background
    TinyUSBDevice.task();
    #endif

    int p[6] = { 0 };
    for (int i = 0; i < 6; i++)
    {
        if (i < 3)
        {
            if (analogRead(i) < 600)
            {
                p[i] = true;
            } else
            {
                p[i] = false;
            }
        } else
        {
            if (analogRead(i) > 200)
            {
                p[i] = true;
            } else
            {
                p[i] = false;
            }
        }
    }

    int buttonState[9] = { 0 };
    int row = -1;
    int col = -1;
    if (p[0] == 1 && p[1] == 0 && p[2] == 0)
    {
        col = 0;
    } else if (p[0] == 0 && p[1] == 1 && p[2] == 0)
    {
        col = 1;
    } else if (p[0] == 0 && p[1] == 0 && p[2] == 1)
    {
        col = 2;
    }

    if (p[3] == 1 && p[4] == 0 && p[5] == 0)
    {
        row = 0;
    } else if (p[3] == 0 && p[4] == 1 && p[5] == 0)
    {
        row = 1;
    } else if (p[3] == 0 && p[4] == 0 && p[5] == 1)
    {
        row = 2;
    }

    buttonState[0] = (row == 0 && col == 0);
    buttonState[1] = (row == 0 && col == 1);
    buttonState[2] = (row == 0 && col == 2);
    buttonState[3] = (row == 1 && col == 0);
    buttonState[4] = (row == 1 && col == 1);
    buttonState[5] = (row == 1 && col == 2);
    buttonState[6] = (row == 2 && col == 0);
    buttonState[7] = (row == 2 && col == 1);
    buttonState[8] = (row == 2 && col == 2);

    if (encLock && digitalRead(9) && digitalRead(10))
    {
        encLock = false;
    }

    if (!encLock && digitalRead(9) && !digitalRead(10))
    {
        encLock = true;
        keycode[0] = HID_KEY_VOLUME_DOWN;
        lockhid = false;
    }

    if (!encLock && !digitalRead(9) && digitalRead(10))
    {
        encLock = true;
        keycode[0] = HID_KEY_VOLUME_UP;
        lockhid = false;
    }

    // not enumerated()/mounted() yet: nothing to do
    if (!TinyUSBDevice.mounted())
    {
        return;
    }

    if (!digitalRead(8)) {
        keycode[0] = HID_KEY_MUTE;
        lockhid = false;
    }


    if (buttonState[0]) {
        consumercode = HID_USAGE_CONSUMER_SCAN_PREVIOUS_TRACK;
        lockcons = false;
    }

    if (buttonState[1]) {
        consumercode = HID_USAGE_CONSUMER_PLAY_PAUSE;
        lockcons = false;
    }


    if (buttonState[2]) {
        consumercode = HID_USAGE_CONSUMER_SCAN_NEXT_TRACK;
        lockcons = false;
    }

    if (buttonState[3]) {
        keycode[0] = HID_KEY_TAB;
        lockhid = false;
    }

    if (buttonState[4]) {
        keycode[0] = HID_KEY_ARROW_UP;
        lockhid = false;
    }

    if (buttonState[5]) {
        keycode[0] = HID_KEY_ENTER;
        lockhid = false;
    }

    if (buttonState[6]) {
        keycode[0] = HID_KEY_ARROW_LEFT;
        lockhid = false;
    }

    if (buttonState[7]) {
        keycode[0] = HID_KEY_ARROW_DOWN;
        lockhid = false;
    }

    if (buttonState[8]) {
        keycode[0] = HID_KEY_ARROW_RIGHT;
        lockhid = false;
    }


    if (!lockhid || keycode[0] != 0) {
        usb_hid.keyboardReport(RID_KEYBOARD, 0, keycode);
        if (keycode[0] == 0) {
            lockhid = true;
        }
    }

    if (!lockcons || consumercode != 0) {
        usb_hid.sendReport16(RID_CONSUMER_CONTROL, consumercode);
        if (consumercode == 0) {
            lockcons = true;
        }
    }

    keycode[0] = 0;
    consumercode = 0;
    delay(10);


    Serial.println("");
    Serial.print(num);
    Serial.print(" ");
    Serial.print(!digitalRead(8));

    Serial.println("");
    Serial.print(buttonState[0]);
    Serial.print(buttonState[1]);
    Serial.print(buttonState[2]);
    Serial.println("");

    Serial.print(buttonState[3]);
    Serial.print(buttonState[4]);
    Serial.print(buttonState[5]);
    Serial.println("");

    Serial.print(buttonState[6]);
    Serial.print(buttonState[7]);
    Serial.print(buttonState[8]);
    Serial.println("");
    Serial.println("");
}
