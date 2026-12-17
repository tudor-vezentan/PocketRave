
const int MIC = A4;

const int WINDOW_MS = 10;
const int MIN_INTERVAL = 150;
const int MAX_PULSE_MS = 150;
const int MIN_THRESHOLD = 10;
const float MIN_RISE = 4.0;

// Clap detection
float baseline = 0;
bool initialized = false;
bool pulse = false;

int peak = 0;
float pulseBaseline = 0;

unsigned long pulseStart = 0;
unsigned long lastClap = 0;
unsigned long clapCount = 0;

// BPM calculation
const int BPM_SAMPLES = 4;

float intervals[BPM_SAMPLES];
int intervalCount = 0;
int intervalIndex = 0;

float bpm = 0;

void updateBPM(unsigned long interval) {

    // Reset dupa o pauza lunga
    if (interval > 2000) {
        intervalCount = 0;
        intervalIndex = 0;
        bpm = 0;
        return;
    }

    // Corectie pentru o bataie ratata
    if (intervalCount >= 2 && bpm > 0) {
        float expected = 60000.0 / bpm;

        if (interval > expected * 1.8 &&
            interval < expected * 2.2) {
            interval = interval / 2;
        }
    }

    // Acceptam intre 40 si 240 BPM
    if (interval < 250 || interval > 1500)
        return;

    intervals[intervalIndex] = interval;

    intervalIndex = (intervalIndex + 1) % BPM_SAMPLES;

    if (intervalCount < BPM_SAMPLES)
        intervalCount++;

    float sum = 0;

    for (int i = 0; i < intervalCount; i++)
        sum += intervals[i];

    float average = sum / intervalCount;

    bpm = 60000.0 / average;
}

void setup() {
    Serial.begin(115200);
    Serial.println("PocketRave - Tap BPM");
    Serial.println("Calibrating...");
}

void loop() {

    int minimum = 1023;
    int maximum = 0;

    unsigned long start = millis();

    // Masurarea amplitudinii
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

    // Calibrare initiala de 2 secunde
    if (now < 2000) {
        baseline = 0.95 * baseline
                 + 0.05 * amplitude;
        return;
    }

    // Prag adaptiv
    float rise = max(MIN_RISE, baseline * 0.8);
    float threshold = max((float)MIN_THRESHOLD,
                          baseline + rise);

    // Inceputul unui impuls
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

                unsigned long interval = pulseStart - lastClap;

                // Calcul BPM
                if (clapCount > 1)
                    updateBPM(interval);

                // Afisare rezultate
                Serial.print("CLAP ");
                Serial.print(clapCount);

                Serial.print(" | Peak: ");
                Serial.print(peak);

                Serial.print(" | Baseline: ");
                Serial.print(pulseBaseline, 1);

                Serial.print(" | Interval: ");

                if (clapCount == 1)
                    Serial.print("-");
                else {
                    Serial.print(interval);
                    Serial.print(" ms");
                }

                Serial.print(" | BPM: ");

                if (intervalCount >= 2)
                    Serial.println(bpm, 1);
                else
                    Serial.println("Calculating...");
                if (intervalCount >= 3) {
                    Serial.print("8,");
                    Serial.println((int)(bpm + 0.5));
                }
                lastClap = pulseStart;
            }

            pulse = false;
        }
    }

    // Adaptare la zgomotul ambiental
    if (!pulse || now - pulseStart > MAX_PULSE_MS) {
        baseline = 0.99 * baseline
                 + 0.01 * amplitude;
    }
}