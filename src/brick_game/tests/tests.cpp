#include <gtest/gtest.h>

#include "../model/model.h"
#include "controller.h"

using namespace s21;

TEST(ControllerTest, Initialization) {
  Controller controller;
  ASSERT_NE(&controller.getGameState(), nullptr);
}

TEST(ControllerTest, UserInputStart) {
  Controller controller;
  controller.userInput(Start, false);
  auto state = controller.getGameState();
  EXPECT_NE(state.pause, 2);
}

TEST(ControllerTest, UserInputPause) {
  Controller controller;
  controller.userInput(Start, false);
  controller.userInput(Pause, false);
  auto state = controller.getGameState();
  EXPECT_EQ(state.pause, 1);
}

TEST(ControllerTest, UserInputDirection) {
  Controller controller;
  controller.userInput(Start, false);
  controller.userInput(Right, false);
  auto state = controller.getGameState();
  EXPECT_TRUE(state.field != nullptr);
}

TEST(ControllerTest, UserInputActionBoost) {
  Controller controller;
  controller.userInput(Start, false);
  auto stateBefore = controller.getGameState();
  int speedBefore = stateBefore.speed;

  controller.userInput(Action, false);
  auto stateAfter = controller.getGameState();

  EXPECT_NE(stateAfter.speed, speedBefore);
}

TEST(ControllerTest, UpdateGameWhenNotPaused) {
  Controller controller;
  controller.userInput(Start, false);
  controller.updateGame();
  auto state = controller.getGameState();
  EXPECT_TRUE(state.field != nullptr);
}

TEST(ModelTest, Initialization) {
  Model model;
  auto& state = model.updateCurrentState();
  EXPECT_EQ(state.level, 1);
  EXPECT_EQ(state.score, 0);
  EXPECT_GE(state.speed, 100);
  EXPECT_TRUE(state.field != nullptr);
}

TEST(ModelTest, StartActionResetsGame) {
  Model model;
  model.StartAction();
  auto& state = model.updateCurrentState();
  EXPECT_EQ(state.pause, 0);
  EXPECT_EQ(state.score, 0);
  EXPECT_EQ(state.level, 1);
}

TEST(ModelTest, PauseActionTogglesPause) {
  Model model;
  model.StartAction();
  auto& state1 = model.updateCurrentState();
  EXPECT_EQ(state1.pause, 0);

  model.PauseAction();
  auto& state2 = model.updateCurrentState();
  EXPECT_EQ(state2.pause, 1);

  model.PauseAction();
  auto& state3 = model.updateCurrentState();
  EXPECT_EQ(state3.pause, 0);
}

TEST(ModelTest, TerminateAction) {
  Model model;
  model.TerminateAction();
  auto& state = model.updateCurrentState();
  EXPECT_EQ(state.pause, 3);
}

TEST(ModelTest, DirectionInputValid) {
  Model model;
  model.StartAction();
  model.DirectionInput(Right);

  auto stateBefore = model.updateCurrentState();
  model.moveSnake();
  model.updateField();
  auto stateAfter = model.updateCurrentState();

  EXPECT_TRUE(stateAfter.field != nullptr);
}

TEST(ModelTest, BoostSpeedToggle) {
  Model model;
  model.StartAction();
  auto& stateBefore = model.updateCurrentState();
  int normalSpeed = stateBefore.speed;

  model.boostSpeed();
  auto& stateDuringBoost = model.updateCurrentState();
  EXPECT_NE(stateDuringBoost.speed, normalSpeed);
  model.boostSpeed();
  auto& stateAfterBoost = model.updateCurrentState();
  EXPECT_EQ(stateAfterBoost.speed, normalSpeed);
}

TEST(ModelTest, SnakeMovement) {
  Model model;
  model.StartAction();
  auto stateBefore = model.updateCurrentState();

  Point initialHead = {0, 0};
  bool foundHead = false;
  for (int i = 0; i < FIELD_HEIGHT && !foundHead; ++i) {
    for (int j = 0; j < FIELD_WIDTH && !foundHead; ++j) {
      if (stateBefore.field[i][j] == 8) {
        initialHead.x = i;
        initialHead.y = j;
        foundHead = true;
      }
    }
  }

  model.moveSnake();
  model.updateField();
  auto stateAfter = model.updateCurrentState();

  Point newHead = {0, 0};
  foundHead = false;
  for (int i = 0; i < FIELD_HEIGHT && !foundHead; ++i) {
    for (int j = 0; j < FIELD_WIDTH && !foundHead; ++j) {
      if (stateAfter.field[i][j] == 8) {
        newHead.x = i;
        newHead.y = j;
        foundHead = true;
      }
    }
  }

  EXPECT_NE(initialHead.x, newHead.x);
}

TEST(ModelTest, AppleSpawn) {
  Model model;
  model.StartAction();
  auto& state = model.updateCurrentState();

  bool appleFound = false;
  for (int i = 0; i < FIELD_HEIGHT && !appleFound; ++i) {
    for (int j = 0; j < FIELD_WIDTH && !appleFound; ++j) {
      if (state.field[i][j] == 7) {
        appleFound = true;
      }
    }
  }

  EXPECT_TRUE(appleFound);
}

TEST(ModelTest, GameOverOnWallCollision) {
  Model model;
  model.StartAction();
  model.gameOver();
  auto& state = model.updateCurrentState();
  EXPECT_EQ(state.pause, 4);
}

// TEST(ModelTest, LevelIncrease) {
//   Model model;
//   model.StartAction();
//   auto& initialState = model.updateCurrentState();

//   for (int i = 0; i < 5; i++) {
//     model.checkAppleCollision(model.make_point(0, 0));
//   }

//   auto& stateAfterApples = model.updateCurrentState();
//   EXPECT_GT(stateAfterApples.level, initialState.level);
// }

TEST(IntegrationTest, FullGameCycle) {
  Controller controller;
  controller.userInput(Start, false);
  auto state1 = controller.getGameState();
  EXPECT_EQ(state1.pause, 0);

  controller.userInput(Right, false);
  controller.updateGame();
  auto state2 = controller.getGameState();
  EXPECT_TRUE(state2.field != nullptr);

  controller.userInput(Pause, false);
  auto state3 = controller.getGameState();
  EXPECT_EQ(state3.pause, 1);

  controller.userInput(Pause, false);
  auto state4 = controller.getGameState();
  EXPECT_EQ(state4.pause, 0);
}

TEST(IntegrationTest, BoostMechanics) {
  Controller controller;
  controller.userInput(Start, false);
  auto initialState = controller.getGameState();

  controller.userInput(Action, false);
  auto boostedState = controller.getGameState();

  controller.userInput(Action, false);
  auto normalState = controller.getGameState();

  EXPECT_NE(initialState.speed, boostedState.speed);
  EXPECT_EQ(initialState.speed, normalState.speed);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}