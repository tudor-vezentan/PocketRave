
const int IR = 8;
const unsigned long DEBOUNCE_MS = 10;

int rawState;
int stableState = -1;
unsigned long lastChange;

void setup() {
    Serial.begin(115200);
    pinMode(IR, INPUT);
    rawState = digitalRead(IR);
    lastChange = millis();
}

void loop() {
    int state = digitalRead(IR);
    unsigned long now = millis();
    if (state != rawState) {
        rawState = state;
        lastChange = now;
    }

    if (rawState != stableState && now - lastChange >= DEBOUNCE_MS) {
        stableState = rawState;
        bool handDetected = stableState == LOW;
        Serial.println(handDetected ? "12,1" : "12,0");
        Serial.println(handDetected ? "HAND DETECTED" : "HAND REMOVED");
    }
}
