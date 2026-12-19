const byte TRIG_PIN = 5;
const byte ECHO_PIN = 6;

const unsigned long MEASUREMENT_INTERVAL_US = 65000;
const unsigned long TRIGGER_PULSE_US = 12;
const unsigned long ECHO_TIMEOUT_US = 30000;
const float FULL_EFFECT_DISTANCE_CM = 6.0;
const int BACKGROUND_MIX = 4;
const byte MISSED_READING_LIMIT = 3;
const float ATTACK_SMOOTHING = 0.55;
const float RELEASE_SMOOTHING = 0.35;
const bool DEBUG_DISTANCE = true;

enum MeasurementState {
    IDLE,
    TRIGGER_HIGH,
    WAITING_FOR_ECHO,
    MEASURING_ECHO
};

MeasurementState state = IDLE;
unsigned long lastMeasurement = 0;
unsigned long stateStarted = 0;
float filteredMix = 0;
int lastSent = -1;
byte missedReadings = 0;
float distanceSamples[3] = {0, 0, 0};
byte nextDistanceSample = 0;
byte distanceSampleCount = 0;
float filteredDistance = 0;

void sendMix() {
    int mix = (int)(filteredMix + 0.5);
    if (mix != lastSent && (lastSent < 0 || mix == 0 || mix == BACKGROUND_MIX || mix == 127
                            || abs(mix - lastSent) >= 3)) {
        Serial.print("7,");
        Serial.println(mix);
        lastSent = mix;
    }
}

float medianDistance() {
    float a = distanceSamples[0];
    float b = distanceSamples[1];
    float c = distanceSamples[2];
    return max(min(a, b), min(max(a, b), c));
}

void reportDistance(float distanceCm) {
    float targetMix = filteredMix;
    if (distanceCm > 0) {
        missedReadings = 0;

        // A very short pulse is outside the sensor's reliable measurement range,
        // but repeated short returns are useful as a saturated near-hand gesture.
        // The three-sample median rejects an isolated short return.
        distanceSamples[nextDistanceSample] = distanceCm;
        nextDistanceSample = (nextDistanceSample + 1) % 3;
        if (distanceSampleCount < 3) {
            distanceSampleCount++;
        }

        if (distanceSampleCount == 3) {
            filteredDistance = medianDistance();
            float distance = max(filteredDistance, FULL_EFFECT_DISTANCE_CM);
            targetMix = max((float)BACKGROUND_MIX, 127.0f * FULL_EFFECT_DISTANCE_CM / distance);
        }
    } else {
        // Brief missed reflections must not jump the effect to zero.
        if (missedReadings < MISSED_READING_LIMIT) {
            missedReadings++;
        }
        if (missedReadings == MISSED_READING_LIMIT) {
            distanceSampleCount = 0;
            nextDistanceSample = 0;
            filteredDistance = 0;
            targetMix = BACKGROUND_MIX;
        }
    }

    float smoothing = targetMix > filteredMix ? ATTACK_SMOOTHING : RELEASE_SMOOTHING;
    filteredMix += smoothing * (targetMix - filteredMix);

    sendMix();
    if (DEBUG_DISTANCE) {
        Serial.print("Distance cm: ");
        Serial.print(distanceCm, 1);
        Serial.print(" | Filtered cm: ");
        Serial.print(filteredDistance, 1);
        Serial.print(" | Mix: ");
        Serial.println(lastSent);
    }
}

void finishMeasurement(float distanceCm) {
    state = IDLE;
    reportDistance(distanceCm);
}

void setup() {
    pinMode(TRIG_PIN, OUTPUT);
    digitalWrite(TRIG_PIN, LOW);
    pinMode(ECHO_PIN, INPUT);
    Serial.begin(115200);
    sendMix();
}

void loop() {
    unsigned long now = micros();

    switch (state) {
        case IDLE:
            if (now - lastMeasurement >= MEASUREMENT_INTERVAL_US) {
                lastMeasurement = now;
                stateStarted = now;
                digitalWrite(TRIG_PIN, HIGH);
                state = TRIGGER_HIGH;
            }
            break;

        case TRIGGER_HIGH:
            if (now - stateStarted >= TRIGGER_PULSE_US) {
                digitalWrite(TRIG_PIN, LOW);
                stateStarted = now;
                state = WAITING_FOR_ECHO;
            }
            break;

        case WAITING_FOR_ECHO:
            if (digitalRead(ECHO_PIN) == HIGH) {
                stateStarted = now;
                state = MEASURING_ECHO;
            } else if (now - stateStarted >= ECHO_TIMEOUT_US) {
                finishMeasurement(0);
            }
            break;

        case MEASURING_ECHO:
            if (digitalRead(ECHO_PIN) == LOW) {
                float distanceCm = (now - stateStarted) / 58.0;
                finishMeasurement(distanceCm);
            } else if (now - stateStarted >= ECHO_TIMEOUT_US) {
                finishMeasurement(0);
            }
            break;
    }
}
