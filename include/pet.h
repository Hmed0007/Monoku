#ifndef PET_H
#define PET_H

#ifdef ARDUINO
    #include <Arduino.h>
#else 
    #include <stdint.h>
    #include <stdbool.h>
#endif

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    STAGE_EGG,
    STAGE_BABY,
    STAGE_CHILD,
    STAGE_TEEN,
    STAGE_ADULT,
    STAGE_SENIOR,
    STAGE_DEAD

} EvolutionStage;

typedef enum{
    CHAR_EGG,
    CHAR_BABY_A,
    CHAR_CHILD_A,
    CHAR_CHILD_B,
    CHAR_TEEN_A,
    CHAR_TEEN_B,
    CHAR_ADULT_A,
    CHAR_ADULT_B,
    CHAR_SENIOR_A,
    CHAR_SENIOR_B

} CharacterID;

typedef struct{
    CharacterID character;
    EvolutionStage stage;

//these are the 8bit stats
    uint8_t hunger;
    uint8_t happy;
    uint8_t discipline;

    uint8_t age;
    uint8_t care_misses;
    uint8_t weight;
    uint8_t poop_count;

//these are the 16bit stats
    uint16_t gp;

//these are the boolean stats
    bool is_sick;
    bool is_sleeping;
    bool lights_on;
}PetState;


#endif