#include "raylib.h"

const int screenWidth = 800;
const int screenHeight = 455;

const int playerWidth = 10;
const int playerHeight = 130;
const float playerSpeed = 350;

typedef enum {
  MENU, PLAYING
} Mode;

typedef struct{
  float x;
  float y;
  int height;
  int width;
  float speed;
  int score;
} Player;

typedef struct {
  float x;
  float y;
  float rad;
  float velX;
  float velY;
} Ball;

typedef struct {
  Mode mode;
  Ball ball;
  Player left;
  Player right;
} GameState;

void initGameState(GameState* state) {
    state->ball = (Ball){
    .x = screenWidth/2.0,
    .y = screenHeight/2.0,
    .rad = 12.0,
    .velX = 900.0,
    .velY = 0.0,
  };

  state->left = (Player){
    .x = 0,
    .y = screenHeight/2.0 - playerHeight/2.0,
    .score = 0,
    .width = playerWidth,
    .height = playerHeight,
    .speed = playerSpeed
  };

  state->right = (Player){
    .x = screenWidth - playerWidth,
    .y = screenHeight/2.0 - playerHeight/2.0,
    .score = 0,
    .width = playerWidth,
    .height = playerHeight,
    .speed = playerSpeed,
  };

  state->mode = MENU;
}

void resetPositions(GameState* state){
  Ball* ball = &state->ball;
  ball->x = screenWidth/2.0;
  ball->y = screenHeight/2.0;
  ball->velY = 0;
  
  Player* pl = &state->left;
  pl->y = screenHeight/2.0 - playerHeight/2.0;

  Player* pr = &state->right;
  pr->y = screenHeight/2.0 - playerHeight/2.0;
}

bool inBounds(float lower, float upper, float val) {
  bool res = val >= lower && val <= upper;
  return res;
}

void updatePhysics(GameState* state, float dt) {
  Ball* ball = &state->ball;
  Player* pl = &state->left;
  Player* pr = &state->right;

  ball->x += ball->velX * dt;
  ball->y += ball->velY * dt;

  if(ball->x >= screenWidth - ball->rad) {
    pl->score++;
    state->mode = MENU;
  } else if (ball->x <= ball->rad) {
    pr->score++;
    state->mode = MENU;
  }

  if(ball->y <= ball->rad && ball->velY < 0) {
    ball->y = ball->rad+1;
    ball->velY *= -1;
  } else if(ball->y >= screenHeight - ball->rad && ball->velY > 0) {
    ball->y = screenHeight - ball->rad -1;
    ball->velY *= -1;
  }

  if(ball->x >= screenWidth - playerWidth - ball->rad) {
    if(inBounds(pr->y, pr->y + playerHeight, ball->y)){
      ball->velX *= -1;
      ball->velY = 2 * (ball->y - (pr->y + playerHeight/2.0f));
    }
  } else if(ball->x <= playerWidth + ball->rad) {
    // Collition player1
    if(inBounds(pl->y, pl->y + playerHeight, ball->y)){
      ball->velX *= -1;
      ball->velY = 2 * (ball->y - (pl->y + playerHeight/2.0f));
    }
  }
}

void updatePlayingInput(GameState* state, float dt){
  Player* pl = &state->left;
  Player* pr = &state->right;

  if(IsKeyDown(KEY_W) && pl->y > 0){
    pl->y -= playerSpeed * dt;
  }

  if(IsKeyDown(KEY_S) && pl->y < screenHeight - playerHeight){
    pl->y += playerSpeed * dt;
  }

  if(IsKeyDown(KEY_UP) && pr->y > 0){
    pr->y -= playerSpeed * dt;
  }

  if(IsKeyDown(KEY_DOWN) && pr->y < screenHeight - playerHeight){
    pr->y += playerSpeed * dt;
  }
}

void drawScreen(const GameState* state, bool debug){
  const Player* pl = &state->left;
  const Player* pr = &state->right;
  const Ball* ball = &state->ball;

  const char* score = TextFormat("%d   %d", pl->score, pr->score);
  int scoreWidth = MeasureText(score, 30);

  BeginDrawing();
  ClearBackground(GRAY);

  DrawText(score, screenWidth/2 - scoreWidth/2, 10, 30, BLACK);
  DrawRectangle(pl->x, pl->y, playerWidth, playerHeight, BLACK);
  DrawRectangle(pr->x, pr->y, playerWidth, playerHeight, BLACK);
  DrawCircle((int)ball->x, (int)ball->y, ball->rad, MAROON);

  if(debug){
    DrawText("Debug:", 0, 10, 20, BLACK);
    DrawText(TextFormat("Ball: x: %f, y: %f", ball->x, ball->y), 0, 35, 20, BLACK);
    DrawText(TextFormat("velX: %f, velY: %f", ball->velX, ball->velY), 0, 60, 20, BLACK);
    DrawText(TextFormat("FPS: %d", GetFPS()), 0, 85, 20, BLACK);
  }

  EndDrawing();
}


int main(void) {
  GameState state;
  initGameState(&state);

  InitWindow(screenWidth, screenHeight, "Raylib");

  bool debug = false;

  SetTargetFPS(90);


  while (!WindowShouldClose()){

    if(IsKeyPressed(KEY_SPACE)){
      resetPositions(&state);
      state.mode = PLAYING;
    }

    if(IsKeyPressed(KEY_F3)){
      debug = !debug;
    }

    if(state.mode == PLAYING){
      float dt = GetFrameTime();
      updatePhysics(&state, dt);
      updatePlayingInput(&state, dt);

    } 
    drawScreen(&state, debug);
  }
  
  CloseWindow();
  return 0;
}
