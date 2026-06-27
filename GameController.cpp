#include "GameController.h"
#include <iostream>

GameController::GameController(GameMode mode)
    : game_(mode) {}

void GameController::run() {
    while (!game_.isGameOver()) {
        view_.draw(game_);
        handleTurn();
    }

    view_.draw(game_);
}

void GameController::handleTurn() {
    std::pair<int, int> move;

    // 根据当前玩家选择对应的 Player 对象
    // 注意：AI 模式暂未实现，人机对战时 O 方暂时也用手动输入
    if (game_.getCurrentPlayer() == CellState::X) {
        move = game_.getHumanX().play(game_.getBoard());
    }
    else {
        move = game_.getHumanO().play(game_.getBoard());
    }

    // 执行落子
    if (!game_.makeMove(move.first, move.second)) {
        std::cout << "落子失败，请重试！\n";
}