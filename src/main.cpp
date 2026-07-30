#include <Arduino.h>
//#include <bluefruit.h>
#include <Adafruit_TinyUSB.h>

// BLEDis bledis;
// BLEHidAdafruit blehid;

// bool hasKeyPressed = false;

bool encLock = false;
int num = 0;
// void startAdv(void) {
//     Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
//     Bluefruit.Advertising.addTxPower();
//     Bluefruit.Advertising.addAppearance(BLE_APPEARANCE_HID_KEYBOARD);
//     Bluefruit.Advertising.addService(blehid);
//     Bluefruit.Advertising.addName();
//     Bluefruit.Advertising.restartOnDisconnect(true);
//     Bluefruit.Advertising.setInterval(32, 244); // in unit of 0.625 ms
//     Bluefruit.Advertising.setFastTimeout(30);   // number of seconds in fast mode
//     Bluefruit.Advertising.start(0);             // 0 = Don't stop advertising after n seconds
// }
// void set_keyboard_led(uint16_t conn_handle, uint8_t led_bitmap) {
//     (void)conn_handle;
//     if (led_bitmap) {
//         ledOn(LED_RED);
//     } else {
//         ledOff(LED_RED);
//     }
// }

void setup() {
    Serial.begin(115200);

    //Serial.begin(115200);
    // Bluefruit.begin();
    // Bluefruit.setTxPower(4);
    // bledis.setManufacturer("Adafruit Industries");
    // bledis.setModel("Bluefruit Feather 52");
    // bledis.begin();
    // blehid.begin();
    // blehid.setKeyboardLedCallback(set_keyboard_led);

    pinMode(0, INPUT_PULLUP);
    pinMode(1, INPUT_PULLUP);
    pinMode(2, INPUT_PULLUP);
    pinMode(3, INPUT_PULLDOWN);
    pinMode(4, INPUT_PULLDOWN);
    pinMode(5, INPUT_PULLDOWN);

    pinMode(8, INPUT_PULLUP);
    pinMode(9, INPUT_PULLUP);
    pinMode(10, INPUT_PULLUP);

    //startAdv();
}

void loop() {

    // if (hasKeyPressed) {
    //     hasKeyPressed = false;
    //     blehid.keyRelease();
    //     delay(5);
    // }

    // if (Serial.available()) {
    //     char ch = (char)Serial.read();
    //     Serial.write(ch);
    //     blehid.keyPress(ch);
    //     hasKeyPressed = true;
    //     delay(5);
    // }

    int p[6] = { 0 };
    for (int i = 0; i < 6; i++) {
        if (i < 3) {
            if (analogRead(i) < 600) {
                p[i] = true;
            } else {
                p[i] = false;
            }
        } else {
            if (analogRead(i) > 200) {
                p[i] = true;
            } else {
                p[i] = false;
            }
        }

    }

    int buttonState[9] = { 0 };
    int row = -1;
    int col = -1;
    if (p[0] == 1 && p[1] == 0 && p[2] == 0) {
        col = 0;
    } else if (p[0] == 0 && p[1] == 1 && p[2] == 0) {
        col = 1;
    } else if (p[0] == 0 && p[1] == 0 && p[2] == 1) {
        col = 2;
    }

    if (p[3] == 1 && p[4] == 0 && p[5] == 0) {
        row = 0;
    } else if (p[3] == 0 && p[4] == 1 && p[5] == 0) {
        row = 1;
    } else if (p[3] == 0 && p[4] == 0 && p[5] == 1) {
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

    if (encLock && digitalRead(9) && digitalRead(10)) {
        encLock = false;
    }

    if (!encLock && digitalRead(9) && !digitalRead(10)) {
        encLock = true;
        num--;
    }

    if (!encLock && !digitalRead(9) && digitalRead(10)) {
        encLock = true;
        num++;
    }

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