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




typedef enum{
    SCREEN_MAIN,
    SCREEN_MENU,
    SCREEN_FEED,
    SCREEN_PLAY,
    SCREEN_STATS,
    SCREEN_DISCIPLINE,
    SCREEN_MEDICINE,
    SCREEN_LIGHTS

}GameScreen;

#define MENU_ITEM_COUNT 6; // the choices available in the menu

typedef struct{
    PetState pet;

    GameScreen screen;
    uint8_t menu_cursor;

    uint32_t last_pet_tick_ms;
    uint32_t last_anim_ms;
    uint32_t last_save_ms;

    uint8_t anim_frame;//toggles be2ween 0 & 1 (animation only got 2 frames)
    bool needs_redraw;

}GameContext;

void game_init(GameContext *g);
void game_update(GameContext *g);



#endif