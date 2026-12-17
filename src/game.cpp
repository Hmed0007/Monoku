#include "game.h"
#include "input.h"

void game_init(GameContext *g){

    input_init();
    Serial.begin(9600);
    //we zero-out all the timing macros
    g->anim_frame = 0; 
    g->last_anim_ms = 0; 
    g->needs_redraw = 0; 
    g->last_pet_tick_ms = 0; 
    g->last_save_ms = 0;
    
    
    // set Monoku to the satarting values, a fresh start !
    g->pet.stage = STAGE_EGG;
    g->pet.character = CHAR_EGG;
    g->pet.age = 0;
    g->pet.care_misses = 0;
    g->pet.discipline = 0;
    g->pet.gp = 0;
    g->pet.happy = 4;
    g->pet.hunger = 4;
    g->pet.is_sick = false;
    g->pet.is_sleeping = false;
    g->pet.lights_on = true;
    g->pet.weight = 5;
    g->pet.poop_count = 0;
};

void game_update(GameContext *g){

    uint32_t now = millis();

    input_update();
    ButtonState btn = input_get();

    //the pet stat decay occurs every 1 min
    if((now - g->last_pet_tick_ms) >= INTERVAL_PET_TICKS ) {
        //placeholder
        g->last_pet_tick_ms = now;
        g->needs_redraw = true;
    }

    if((now - g->last_anim_ms) >= INTERVAL_ANIM){
        g->anim_frame = !g->anim_frame; //this is cause right now we have 2 frames per animation (if it isnt frame 0 its 1)
        g->last_anim_ms = now;
        g->needs_redraw = true;        
    }

    if(now - g->last_save_ms >= INTERVAL_SAVE){
        //placeholder
        g->last_save_ms = now;
    }

    // Temporary test — print to serial when button A pressed
    if (btn.a_pressed) {
        // We'll route this into game logic in Chapter 5
        // For now just a placeholder
    }

    
    // Input, sound, display checks go here later

    input_clear();
}