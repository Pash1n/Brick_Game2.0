#include "snake_adapter.h"
#include "../../brick_game/snake/controller/controller.h"

static int snake_display_field[20][10];

SnakeAdapter::SnakeAdapter() {
    controller_ = new s21::Controller();
}

SnakeAdapter::~SnakeAdapter() {
    delete controller_;
}

void SnakeAdapter::userInput(UserAction_t action, bool hold) {
    controller_->userInput(action, hold);
}

GameInfo_t SnakeAdapter::getGameState() {
    GameInfo_t state = controller_->getGameState();
    
    static int* field_ptrs[20];
    for (int i = 0; i < 20; i++) {
        field_ptrs[i] = snake_display_field[i];
    }
    
    if (state.field) {
        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 10; x++) {
                snake_display_field[y][x] = state.field[y][x];
            }
        }
    }
    
    state.field = field_ptrs;
    return state;
}

void SnakeAdapter::updateGame() {
    controller_->updateGame();
}