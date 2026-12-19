#include "game.h"
#include "input.h"
#include "display.h"

static const GameScreen MENU_TARGETS[MENU_ITEM_COUNT] = { //the 6 is temporary placeholder for MENU_ITEM_COUNT since idk whjy it gives an error here
    SCREEN_FEED, SCREEN_PLAY, SCREEN_STATS, //2 fix later
    SCREEN_DISCIPLINE, SCREEN_MEDICINE, SCREEN_LIGHTS
};

//the transition
static void change_screen(GameContext *g, GameScreen next){
    g->screen = next;
    g->needs_redraw = true;

    Serial.print(F("screen ->"));//temporary debug
    Serial.println(next);

}

//state handlers
static void screen_main_update(GameContext *g, const ButtonState *btn){
    if(btn->a_pressed){
        g->menu_cursor = 0;
        change_screen(g, SCREEN_MENU);
    }
}

//a: move cursor/open menu 
//b: confirnm
//c: back
static void screen_menu_update(GameContext *g, const ButtonState *btn){
    if(btn->a_pressed){
        g->menu_cursor = (g->menu_cursor + 1) % MENU_ITEM_COUNT;
        g->needs_redraw = true;
        Serial.print(F("cursor ="));//kifkif this is to debug
        Serial.println(g->menu_cursor);
    }
    if (btn->b_pressed){
        change_screen(g, MENU_TARGETS[g->menu_cursor]);
    }
    if (btn->c_pressed){
        change_screen(g, SCREEN_MAIN);
    }
}

//placeholder for now (shared by all sub-screens until we get 2 em)
static void screen_placeholder_update(GameContext *g, const ButtonState *btn){
    if(btn->c_pressed){
        change_screen(g, SCREEN_MENU);
    }
}

//timers (better if they have a dedicated function)
static void update_timers(GameContext *g){

    uint32_t now = millis();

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
        //placeholder (writing the save logic here)
        g->last_save_ms = now;
    }


}





void game_init(GameContext *g){

    input_init();
    display_init();
    Serial.begin(9600);
    //we zero-out all the macros
    g->screen = SCREEN_MAIN;
    g->menu_cursor = 0;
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


    input_update();
    ButtonState btn = input_get();

    update_timers(g);

    switch (g->screen)
    {
    case SCREEN_MAIN: screen_main_update(g, &btn); break;
    case SCREEN_MENU: screen_menu_update(g, &btn); break;
    case SCREEN_FEED:
    case SCREEN_PLAY:
    case SCREEN_STATS:
    case SCREEN_DISCIPLINE:
    case SCREEN_MEDICINE:
    case SCREEN_LIGHTS:screen_placeholder_update(g, &btn); break;
    
    default:
        break;
    }
    if (g->needs_redraw) {
        display_draw(g);
        g->needs_redraw = false;
    }
    input_clear();
}