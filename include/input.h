#ifndef INPUT_H
#define INPUT_H

#ifdef ARDUINO
    #include <Arduino.h>
#else 
    #include <stdint.h>
    #include <stdbool.h>
#endif

#include <stdint.h>
#include <stdbool.h>

//pin assignments
#define  BTN_A_PIN 2 //left
#define  BTN_B_PIN 3 //middle
#define  BTN_C_PIN 4 //right

#define DEBOUNCE_MS 20

typedef struct{
    bool a_pressed;
    bool b_pressed;
    bool c_pressed;
    bool a_held;
    bool b_held;
    bool c_held;

}ButtonState;

void input_init(void);
void input_update(void);
void input_clear(void);
ButtonState input_get(void);


#endif