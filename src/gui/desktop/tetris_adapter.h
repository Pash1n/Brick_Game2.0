#ifndef TETRIS_ADAPTER_H
#define TETRIS_ADAPTER_H

#include "../../brick_game/common/types.h"
#ifdef __cplusplus
extern "C" {
#endif

#include "../../brick_game/tetris/game/tetris_core.h"

#ifdef __cplusplus
}
#endif

#include "game_adapter.h"

// extern "C" {
// void init_game();
// void userInput(UserAction_t action, bool hold);
// GameInfo_t updateCurrentState(void);
// }

class TetrisAdapter : public Adapter {
 public:
  TetrisAdapter();
  ~TetrisAdapter() override = default;

  void userInput(UserAction_t action, bool hold) override;
  GameInfo_t getGameState() override;
  void updateGame() override;
};

#endif