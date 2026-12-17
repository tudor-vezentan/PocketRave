
const int potPins[] = {A0, A1, A2, A3};
int lastValues[] = {-1, -1, -1, -1};

const int CLK = 2;
const int DT = 3;
const int SW = 4;

int lastCLK;
int lastSW;
int stableSW;

unsigned long lastPotRead = 0;
unsigned long lastButtonChange = 0;

void setup() {
    Serial.begin(115200);

    pinMode(CLK, INPUT_PULLUP);
    pinMode(DT, INPUT_PULLUP);
    pinMode(SW, INPUT_PULLUP);

    lastCLK = digitalRead(CLK);
    lastSW = digitalRead(SW);
    stableSW = lastSW;
}

void loop() {
    // Potentiometre
    if (millis() - lastPotRead >= 20) {
        lastPotRead = millis();

        for (int i = 0; i < 4; i++) {
            int value = map(analogRead(potPins[i]),
                            0, 1023, 0, 127);

            if (value != lastValues[i]) {
                Serial.print(i + 1);
                Serial.print(",");
                Serial.println(value);

                lastValues[i] = value;
            }
        }
    }

    // Encoder - rotatie
    int currentCLK = digitalRead(CLK);

    if (currentCLK != lastCLK) {
        if (digitalRead(DT) != currentCLK)
            Serial.println("5,1");
        else
            Serial.println("5,-1");
    }

    lastCLK = currentCLK;

    // Encoder - buton cu debounce
    int currentSW = digitalRead(SW);

    if (currentSW != lastSW) {
        lastButtonChange = millis();
        lastSW = currentSW;
    }

    if (millis() - lastButtonChange >= 25) {
        if (currentSW != stableSW) {
            stableSW = currentSW;

            Serial.print("6,");
            Serial.println(stableSW == LOW ? 1 : 0);
        }
    }
}