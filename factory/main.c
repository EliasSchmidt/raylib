#include "raylib.h"
#define MAX 128

typedef enum {
  IRON,
  COPPER,
} Type; 

typedef struct {
  int itemsPerSecond;
  Type type;
} Producer;

typedef struct {
  int items;
  Type type;
} Consumer;

typedef struct {
  Vector2 vertices[MAX];
} Belt;

typedef struct {
  Producer producer[MAX];
  Consumer consumer[MAX];
  Belt belts[MAX];
} FactoryState;

void initGame(FactoryState* state){
  state->producer[0] = (Producer){
    .itemsPerSecond = 12,
    .type = IRON
  };

  state->consumer[0] = (Consumer){
    .items = 0,
    .type = IRON
  };


}

void updateFactory(FactoryState* state){
  Producer* p = state->producer;

}

void updatePlayingInput(){}

int main() {
  InitWindow(800, 600, "Factory");

  SetTargetFPS(90);

  while (!WindowShouldClose()){

  }
  CloseWindow();
  return 0;
}
