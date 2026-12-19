#include <util/atomic.h>
#include <avr/interrupt.h>

const byte ENCODER_COUNT = 4;
const byte CLOCK_PINS[] = {2, 4, 6, 8};
const byte DATA_PINS[] = {3, 5, 7, 9};
const byte SWITCH_PINS[] = {10, 11, 12, A0};
const unsigned long DEBOUNCE_MS = 25;
const unsigned long REPORT_MS = 200;

// Previous and current two-bit quadrature states index this transition table.
const int8_t TRANSITIONS[] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

volatile byte previousState[ENCODER_COUNT];
volatile long ticks[ENCODER_COUNT] = {};
volatile unsigned long invalidTransitions[ENCODER_COUNT] = {};
long lastTicks[ENCODER_COUNT] = {};
unsigned long lastInvalid[ENCODER_COUNT] = {};
bool rawSwitch[ENCODER_COUNT];
bool stableSwitch[ENCODER_COUNT];
unsigned long switchChanged[ENCODER_COUNT] = {};
unsigned long lastReport = 0;

byte readState(byte encoder, byte portD, byte portB) {
    byte pair = encoder < 3 ? (portD >> (2 + encoder * 2)) : portB;
    // CLK is the lower-numbered physical pin; DT is the next one.
    return ((pair & 1) << 1) | ((pair >> 1) & 1);
}

void scanRotation() {
    byte portD = PIND;
    byte portB = PINB;
    for (byte i = 0; i < ENCODER_COUNT; i++) {
        byte state = readState(i, portD, portB);
        byte old = previousState[i];
        if (state == old) continue;
        if ((state ^ old) == 3) invalidTransitions[i]++;
        else ticks[i] += TRANSITIONS[(old << 2) | state];
        previousState[i] = state;
    }
}

ISR(PCINT2_vect) { scanRotation(); }
ISR(PCINT0_vect) { scanRotation(); }

void printEncoder(byte i) {
    Serial.print(F("E"));
    Serial.print(i + 1);
}

void reportRotation(unsigned long elapsedMs) {
    long current[ENCODER_COUNT];
    unsigned long errors[ENCODER_COUNT];
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        for (byte i = 0; i < ENCODER_COUNT; i++) {
            current[i] = ticks[i];
            errors[i] = invalidTransitions[i];
        }
    }
    for (byte i = 0; i < ENCODER_COUNT; i++) {
        long delta = current[i] - lastTicks[i];
        if (!delta && errors[i] == lastInvalid[i]) continue;
        printEncoder(i);
        Serial.print(F(" ticks="));
        Serial.print(current[i]);
        Serial.print(F(" delta="));
        Serial.print(delta);
        Serial.print(F(" ticks/s="));
        Serial.print(delta * 1000L / long(elapsedMs));
        Serial.print(F(" invalid="));
        Serial.println(errors[i]);
        lastTicks[i] = current[i];
        lastInvalid[i] = errors[i];
    }
}

void setup() {
    Serial.begin(115200);
    for (byte i = 0; i < ENCODER_COUNT; i++) {
        pinMode(CLOCK_PINS[i], INPUT_PULLUP);
        pinMode(DATA_PINS[i], INPUT_PULLUP);
        pinMode(SWITCH_PINS[i], INPUT_PULLUP);
        rawSwitch[i] = stableSwitch[i] = digitalRead(SWITCH_PINS[i]);
        previousState[i] = readState(i, PIND, PINB);
    }
    // D2–D7 use PCINT2; D8–D9 use PCINT0 on the ATmega328P Uno.
    PCMSK2 |= 0b11111100;
    PCMSK0 |= 0b00000011;
    PCIFR = _BV(PCIF2) | _BV(PCIF0);
    PCICR |= _BV(PCIE2) | _BV(PCIE0);
    lastReport = millis();
    Serial.println(F("PocketRave four KY-040 test | E1 E2 E3 E4"));
    Serial.println(F("Rotate or press an encoder. Send r to reset counts."));
}

void loop() {
    unsigned long now = millis();
    for (byte i = 0; i < ENCODER_COUNT; i++) {
        bool level = digitalRead(SWITCH_PINS[i]);
        if (level != rawSwitch[i]) {
            rawSwitch[i] = level;
            switchChanged[i] = now;
        }
        if (level != stableSwitch[i] && now - switchChanged[i] >= DEBOUNCE_MS) {
            stableSwitch[i] = level;
            printEncoder(i);
            Serial.println(level == LOW ? F(" button pressed") : F(" button released"));
        }
    }

    if (Serial.available() && Serial.read() == 'r') {
        ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
            for (byte i = 0; i < ENCODER_COUNT; i++) {
                ticks[i] = 0;
                invalidTransitions[i] = 0;
                lastTicks[i] = 0;
                lastInvalid[i] = 0;
            }
        }
        lastReport = now;
        Serial.println(F("Counts reset."));
    }
    if (now - lastReport >= REPORT_MS) {
        reportRotation(now - lastReport);
        lastReport = now;
    }
}
