#ifndef GAME_H
#define GAME_H

#ifdef ARDUINO
    #include <Arduino.h>
#else 
    #include <stdint.h>
    #include <stdbool.h>
#endif

#include <stdint.h>
#include <stdbool.h>

#include "pet.h"

//defining time intervals for different macros
#define INTERVAL_PET_TICKS 60000UL  //UL = UNSIGNED LONG
#define INTERVAL_ANIM      500UL  
#define INTERVAL_SAVE      300000UL 


typedef struct{
    PetState pet;

    uint32_t last_pet_tick_ms;
    uint32_t last_anim_ms;
    uint32_t last_save_ms;

    uint8_t anim_frame;
    bool needs_redraw;

}GameContext;

void game_init(GameContext *g);
void game_update(GameContext *g);



#endif