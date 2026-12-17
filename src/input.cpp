#include "input.h"

// Internal state — not exposed outside this file
static ButtonState _state;

// Per-button tracking
static bool     _prev_raw[3];       // raw pin state last iteration
static bool     _stable[3];         // WHat is the last stable (debounced) state
static uint32_t _last_change_ms[3]; // when pin state last changed

static const uint8_t PINS[3] = { BTN_A_PIN, BTN_B_PIN, BTN_C_PIN };

void input_init(void) {
    for (uint8_t i = 0; i < 3; i++) {
        pinMode(PINS[i], INPUT_PULLUP);
        _prev_raw[i]      = HIGH;
        _stable[i]        = HIGH;   // unpressed = HIGH with pull-up
        _last_change_ms[i]= 0;
    }
    _state = {false, false, false, false, false, false};
}

static void _update_single(uint8_t idx) {
    bool raw = digitalRead(PINS[idx]);
    uint32_t now = millis();

    // Detect raw change — start the debounce timer
    if (raw != _prev_raw[idx]) {
        _last_change_ms[idx] = now;
        _prev_raw[idx]       = raw;
    }

    // Only trust the state if it's been stable for DEBOUNCE_MS
    if ((now - _last_change_ms[idx]) >= DEBOUNCE_MS) {
        bool prev_stable = _stable[idx];
        _stable[idx]     = raw;

        // pressed = was HIGH (unpressed), now LOW (pressed) — fires once
        bool *pressed = (idx == 0) ? &_state.a_pressed
                      : (idx == 1) ? &_state.b_pressed
                      :              &_state.c_pressed;
        bool *held    = (idx == 0) ? &_state.a_held
                      : (idx == 1) ? &_state.b_held
                      :              &_state.c_held;

        *held    = (_stable[idx] == LOW);
        *pressed = (prev_stable == HIGH && _stable[idx] == LOW);
    }
}

void input_update(void) {
    for (uint8_t i = 0; i < 3; i++) {
        _update_single(i);
    }
}

ButtonState input_get(void) { return _state; }

void input_clear(void) {
    // Clear one-shot pressed flags after game logic has consumed them
    _state.a_pressed = false;
    _state.b_pressed = false;
    _state.c_pressed = false;
}