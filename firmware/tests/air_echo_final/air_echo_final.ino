const byte TRIG_PIN = 5;
const byte ECHO_PIN = 6;

const unsigned long MEASUREMENT_INTERVAL_US = 90000;
const unsigned long TRIGGER_PULSE_US = 12;
const unsigned long ECHO_TIMEOUT_US = 5000;
const int MIN_DISTANCE_MM = 80;
const int MAX_DISTANCE_MM = 300;
const int RELEASE_DISTANCE_MM = 350;
const int MAX_INTENSITY = 90;
const byte REQUIRED_VALID_READINGS = 5;
const byte REQUIRED_RELEASE_READINGS = 4;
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
unsigned long echoWindowStarted = 0;
float filteredMix = 0;
int lastSent = -1;
byte consecutiveValidReadings = 0;
byte consecutiveReleaseReadings = 0;
float filteredDistanceMm = 0;

void sendMix() {
    int mix = (int)(filteredMix + 0.5);
    if (mix != lastSent) {
        Serial.print("7,");
        Serial.println(mix);
        lastSent = mix;
    }
}

void reportDistance(float distanceCm) {
    float distanceMm = distanceCm * 10.0;
    bool active = consecutiveValidReadings == REQUIRED_VALID_READINGS;
    bool insideActivationZone = distanceMm >= MIN_DISTANCE_MM && distanceMm <= MAX_DISTANCE_MM;
    bool holdMix = false;

    if (active) {
        if (distanceMm > 0 && distanceMm <= RELEASE_DISTANCE_MM) {
            // An active gesture can move closer or slightly beyond the entry zone.
            float distance = constrain(distanceMm, (float)MIN_DISTANCE_MM, (float)MAX_DISTANCE_MM);
            filteredDistanceMm = 0.7 * filteredDistanceMm + 0.3 * distance;
            consecutiveReleaseReadings = 0;
        } else if (++consecutiveReleaseReadings >= REQUIRED_RELEASE_READINGS) {
            consecutiveValidReadings = 0;
            consecutiveReleaseReadings = 0;
            filteredDistanceMm = 0;
        } else {
            holdMix = true;
        }
    } else if (insideActivationZone) {
        // Start each intentional gesture with a fresh distance filter.
        if (consecutiveValidReadings == 0) {
            filteredDistanceMm = distanceMm;
        } else {
            filteredDistanceMm = 0.7 * filteredDistanceMm + 0.3 * distanceMm;
        }
        if (consecutiveValidReadings < REQUIRED_VALID_READINGS) {
            consecutiveValidReadings++;
        }
    } else {
        consecutiveValidReadings = 0;
        filteredDistanceMm = 0;
    }

    if (!holdMix) {
        float target = 0;
        if (consecutiveValidReadings == REQUIRED_VALID_READINGS) {
            target = MAX_INTENSITY * (MAX_DISTANCE_MM - filteredDistanceMm)
                     / (MAX_DISTANCE_MM - MIN_DISTANCE_MM);
            target = constrain(target, 0.0f, (float)MAX_INTENSITY);
        }
        filteredMix = (filteredMix + target) / 2.0;
        if (target == 0 && filteredMix < 0.5) {
            filteredMix = 0;
        }
    }

    sendMix();
    if (DEBUG_DISTANCE) {
        Serial.print("Distance cm: ");
        Serial.print(distanceCm, 1);
        Serial.print(" | Filtered cm: ");
        Serial.print(filteredDistanceMm / 10.0, 1);
        Serial.print(" | Valid: ");
        Serial.print(consecutiveValidReadings);
        Serial.print("/5 | Active: ");
        Serial.print(consecutiveValidReadings == REQUIRED_VALID_READINGS ? "yes" : "no");
        Serial.print(" | Release: ");
        Serial.print(consecutiveReleaseReadings);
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
                echoWindowStarted = now;
                state = WAITING_FOR_ECHO;
            }
            break;

        case WAITING_FOR_ECHO:
            if (now - echoWindowStarted >= ECHO_TIMEOUT_US) {
                finishMeasurement(0);
            } else if (digitalRead(ECHO_PIN) == HIGH) {
                stateStarted = now;
                state = MEASURING_ECHO;
            }
            break;

        case MEASURING_ECHO:
            if (now - echoWindowStarted >= ECHO_TIMEOUT_US) {
                finishMeasurement(0);
            } else if (digitalRead(ECHO_PIN) == LOW) {
                float distanceCm = (now - stateStarted) / 58.0;
                finishMeasurement(distanceCm);
            }
            break;
    }
}
