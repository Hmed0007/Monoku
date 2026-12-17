#include <Arduino.h>

#include "pet.h"
#include "game.h"

GameContext g;

// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  game_init(&g);
}

void loop() {
  // put your main code here, to run repeatedly:
  game_update(&g);
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}