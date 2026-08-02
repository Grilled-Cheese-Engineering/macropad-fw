#include "Adafruit_TinyUSB.h"
#include <Arduino.h>
#include <bluefruit.h>
#include <xiaobattery.h>
#include <arduino-timer.h>

Xiao battery;

auto batTimer = timer_create_default();


BLEDis bledis;
BLEBas  blebas;
BLEHidAdafruit blehid;

bool hasKeyPressed = false;

bool lockhid = false;
bool lockcons = false;
bool encLock = false;
int num = 0;

enum { RID_KEYBOARD = 1, RID_CONSUMER_CONTROL };

uint8_t const desc_hid_report[] = { TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(RID_KEYBOARD)),TUD_HID_REPORT_DESC_CONSUMER(HID_REPORT_ID(RID_CONSUMER_CONTROL)) };

Adafruit_USBD_HID usb_hid;

uint8_t keycode[6] = { 0 };
int consumercode = 0;

int getLiPoPercentage(float voltage) {
    float maxVolts = 4.2;
    float minVolts = 3.3;

    int percent = (int)((voltage - minVolts) / (maxVolts - minVolts) * 100.0);

    if (percent > 100) percent = 100;
    if (percent < 0)   percent = 0;

    return percent;
}

bool setBatPercentage(void*) {
    blebas.write(getLiPoPercentage(battery.GetBatteryVoltage()));
    return true;
}

void startAdv(void) {
    Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
    Bluefruit.Advertising.addTxPower();
    Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
    Bluefruit.Advertising.addService(blehid);
    Bluefruit.setName("3x3 macro pad");
    Bluefruit.Advertising.addName();
    Bluefruit.Advertising.restartOnDisconnect(true);
    Bluefruit.Advertising.setInterval(32, 244);
    Bluefruit.Advertising.setFastTimeout(30);
    Bluefruit.Advertising.start(0);
}

void set_keyboard_led(uint16_t conn_handle, uint8_t led_bitmap) {
    (void)conn_handle;
    if (led_bitmap) {
        ledOn(LED_RED);
    } else {
        ledOff(LED_RED);
    }
}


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

    Bluefruit.begin();
    Bluefruit.setTxPower(4);

    bledis.setManufacturer("Adafruit Industries");
    bledis.setModel("Bluefruit Feather 52");
    bledis.begin();


    blehid.begin();
    blehid.setKeyboardLedCallback(set_keyboard_led);

    blebas.begin();
    setBatPercentage(NULL);

    batTimer.every(20000, setBatPercentage);
    startAdv();
}

void loop() {
    #ifdef TINYUSB_NEED_POLLING_TASK
    TinyUSBDevice.task();
    #endif

    int p[6] = { 0 };
    for (int i = 0; i < 6; i++)
    {
        // Serial.print(analogRead(i));
        // Serial.print(" ");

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
        consumercode = HID_USAGE_CONSUMER_VOLUME_DECREMENT;
        lockcons = false;
    }

    if (!encLock && !digitalRead(9) && digitalRead(10))
    {
        encLock = true;
        consumercode = HID_USAGE_CONSUMER_VOLUME_INCREMENT;
        lockcons = false;
    }

    // not enumerated()/mounted() yet: nothing to do
    // if (!TinyUSBDevice.mounted())
    // {
    //     return;
    // }

    if (!digitalRead(8)) {
        consumercode = HID_USAGE_CONSUMER_MUTE;
        lockcons = false;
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
        blehid.keyboardReport(0, keycode);
        if (keycode[0] == 0) {
            lockhid = true;
        }
    }

    if (!lockcons || consumercode != 0) {
        usb_hid.sendReport16(RID_CONSUMER_CONTROL, consumercode);
        blehid.consumerReport(consumercode);
        if (consumercode == 0) {
            lockcons = true;
        }
    }

    keycode[0] = 0;
    consumercode = 0;
    delay(2);

    // Serial.println("");
    // Serial.print(num);
    // Serial.print(" ");
    // Serial.print(!digitalRead(8));

    // Serial.println("");
    // Serial.print(buttonState[0]);
    // Serial.print(buttonState[1]);
    // Serial.print(buttonState[2]);
    // Serial.println("");

    // Serial.print(buttonState[3]);
    // Serial.print(buttonState[4]);
    // Serial.print(buttonState[5]);
    // Serial.println("");

    // Serial.print(buttonState[6]);
    // Serial.print(buttonState[7]);
    // Serial.print(buttonState[8]);
    // Serial.println("");
    // Serial.println("");

    batTimer.tick();
}