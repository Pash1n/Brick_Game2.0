#ifndef SNAKE_ADAPTER_H
#define SNAKE_ADAPTER_H

#include "game_adapter.h"

// Предварительное объявление чтобы избежать включения заголовка
namespace s21 {
    class Controller;
}

class SnakeAdapter : public Adapter {
public:
    SnakeAdapter();
    ~SnakeAdapter() override;
    
    void userInput(UserAction_t action, bool hold) override;
    GameInfo_t getGameState() override;
    void updateGame() override;

private:
    s21::Controller* controller_;
};

#endif