
const int MIC = A4;

const int WINDOW_MS = 10;
const int MIN_INTERVAL = 150;
const int MAX_PULSE_MS = 150;
const int MIN_THRESHOLD = 10;
const float MIN_RISE = 4.0;

float baseline = 0;
bool initialized = false;
bool pulse = false;

int peak = 0;
float pulseBaseline = 0;

unsigned long pulseStart = 0;
unsigned long lastClap = 0;
unsigned long clapCount = 0;

void setup() {
    Serial.begin(115200);
}

void loop() {
    int minimum = 1023;
    int maximum = 0;

    unsigned long start = millis();

    while (millis() - start < WINDOW_MS) {
        int value = analogRead(MIC);

        if (value < minimum)
            minimum = value;

        if (value > maximum)
            maximum = value;
    }

    int amplitude = maximum - minimum;
    unsigned long now = millis();

    if (!initialized) {
        baseline = amplitude;
        initialized = true;
    }

    // Calibrare initiala
    if (now < 2000) {
        baseline = 0.95 * baseline
                 + 0.05 * amplitude;
        return;
    }

    float rise = max(MIN_RISE, baseline * 0.8);
    float threshold = max((float)MIN_THRESHOLD,
                          baseline + rise);

    // Inceputul impulsului
    if (!pulse && amplitude >= threshold) {
        pulse = true;
        pulseStart = now;
        pulseBaseline = baseline;
        peak = amplitude;
    }

    if (pulse) {
        peak = max(peak, amplitude);

        // Sfarsitul impulsului
        if (amplitude <= pulseBaseline + 2) {
            unsigned long duration = now - pulseStart;

            if (duration <= MAX_PULSE_MS &&
                pulseStart - lastClap >= MIN_INTERVAL) {

                clapCount++;

                Serial.print("CLAP ");
                Serial.print(clapCount);

                Serial.print(" | Peak: ");
                Serial.print(peak);

                Serial.print(" | Baseline: ");
                Serial.print(pulseBaseline, 1);

                Serial.print(" | Interval: ");

                if (clapCount == 1)
                    Serial.println("-");
                else {
                    Serial.print(pulseStart - lastClap);
                    Serial.println(" ms");
                }

                lastClap = pulseStart;
            }

            pulse = false;
        }
    }

    // Adaptare lenta la zgomotul ambiental
    if (!pulse || now - pulseStart > MAX_PULSE_MS) {
        baseline = 0.99 * baseline
                 + 0.01 * amplitude;
    }
}