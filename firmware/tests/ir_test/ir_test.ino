
const int IR = 8;

int lastState = -1;

void setup() {
    Serial.begin(115200);
    pinMode(IR, INPUT);
}

void loop() {
    int state = digitalRead(IR);

    if (state != lastState) {
        if (state == LOW)
            Serial.println("HAND DETECTED");
        else
            Serial.println("HAND REMOVED");

        lastState = state;
    }

    delay(10);
}