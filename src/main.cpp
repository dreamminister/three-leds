#include <Arduino.h>

enum class LedState : uint8_t {
    OFF = LOW,  // 0
    ON = HIGH   // 1
};

constexpr uint8_t LED1_PIN = 5;
constexpr uint8_t LED2_PIN = 7;
constexpr uint8_t LED3_PIN = 17;

constexpr uint32_t LED1_INTERVAL = 200;
constexpr uint32_t LED2_INTERVAL = 500;
constexpr uint32_t LED3_INTERVAL = 1000;

inline LedState toggleState(LedState currentState) {
    return (currentState == LedState::OFF) ? LedState::ON : LedState::OFF;
}

void updateLed(const uint32_t currentMillis, uint32_t& previousMillis, const uint32_t interval, const uint8_t pin, LedState& ledState) {
    if (currentMillis - previousMillis >= interval) {
        previousMillis = currentMillis;
        
        ledState = toggleState(ledState);
        
        digitalWrite(pin, static_cast<uint8_t>(ledState));
    }
}

void setup() {
    pinMode(LED1_PIN, OUTPUT);
    pinMode(LED2_PIN, OUTPUT);
    pinMode(LED3_PIN, OUTPUT);

    digitalWrite(LED1_PIN, LOW);
    digitalWrite(LED2_PIN, LOW);
    digitalWrite(LED3_PIN, LOW);
}

void loop() {
    static uint32_t previousMillisLed1 = 0;
    static uint32_t previousMillisLed2 = 0;
    static uint32_t previousMillisLed3 = 0;

    static LedState stateLed1 = LedState::OFF;
    static LedState stateLed2 = LedState::OFF;
    static LedState stateLed3 = LedState::OFF;

    const uint32_t currentMillis = millis();

    updateLed(currentMillis, previousMillisLed1, LED1_INTERVAL, LED1_PIN, stateLed1);
    updateLed(currentMillis, previousMillisLed2, LED2_INTERVAL, LED2_PIN, stateLed2);
    updateLed(currentMillis, previousMillisLed3, LED3_INTERVAL, LED3_PIN, stateLed3);
}