#include <Arduino.h>
#include <avr/pgmspace.h>
#include <U8g2lib.h>
#include <string.h>
#include "display.h"
#include "game.h"



//"_1_" = page mode, 128-byte buffer
//HW_I2C = Nano's A4/A5 pins
static U8G2_SSD1306_128X64_NONAME_1_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

//these are the menu labels in flash mem
static const char L0[] PROGMEM = "FEED";
static const char L1[] PROGMEM = "PLAY";
static const char L2[] PROGMEM = "STATS";
static const char L3[] PROGMEM = "DISCIPLINE";
static const char L4[] PROGMEM = "MEDICINE";
static const char L5[] PROGMEM = "LIGHTS";


static const char *const MENU_LABELS[MENU_ITEM_COUNT] PROGMEM ={
    L0, L1, L2, L3, L4, L5
};

static void get_label(uint8_t i, char *buf){
    strcpy_P(buf, (PGM_P)pgm_read_ptr(&MENU_LABELS[i]));

}

//per screen draw functions
static void draw_main(const GameContext *g){
    u8g2.setCursor(0,10);
    u8g2.print(F("HUNGER "));
    u8g2.print(g->pet.hunger);

    u8g2.setCursor(0,22);
    u8g2.print(F("HAPPY "));
    u8g2.print(g->pet.happy);

    //proof that the animation works just the box jumpin round
    u8g2.drawBox(56 + g->anim_frame * 12, 40, 8, 8);
}

static void draw_menu( const GameContext *g){
    char buf[12];
    for(uint8_t i=0; i < MENU_ITEM_COUNT; i++){
        uint8_t y = 10 + i * 10;
        if(i == g->menu_cursor){
            u8g2.setCursor(0, y);
            u8g2.print('>');
        }
        get_label(i, buf);
        u8g2.drawStr(10, y, buf);
    }

}

static void draw_placeholder(const GameContext *g){
    char buf[12];
    get_label(g->screen - SCREEN_FEED, buf);
    u8g2.drawStr(0, 10, buf);
    u8g2.drawStr(0, 62, "C: BACK");
}

void display_init(void){
    u8g2.begin();
    u8g2.setBusClock(400000);
    u8g2.setFont(u8g2_font_6x10_tr);
}

void display_draw(const GameContext *g){
    u8g2.firstPage();
    do {
        switch (g->screen)
        {
        case SCREEN_MAIN: draw_main(g); break;
        case SCREEN_MENU: draw_menu(g); break;
        default:  draw_placeholder(g); break;
        }
    }while (u8g2.nextPage());
    
}