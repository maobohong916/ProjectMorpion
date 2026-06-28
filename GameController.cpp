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
    // 循环直到落子成功（防止因意外原因失败后跳过该玩家回合）
    while (true) {
        std::pair<int, int> move;

        // 根据当前玩家选择对应的 Player 对象
        if (game_.getCurrentPlayer() == CellState::X) {
            move = game_.getHumanX().play(game_.getBoard());
        }
        else if (game_.getMode() == GameMode::HumanVsAI) {
            // 人机对战模式：O 方由 AI 自动落子
            std::cout << "AI 正在思考...\n";
            move = game_.getAIPlayer().play(game_.getBoard());
        }
        else {
            move = game_.getHumanO().play(game_.getBoard());
        }

        // 执行落子
        if (game_.makeMove(move.first, move.second)) {
            break;  // 落子成功，退出循环
        }

        std::cout << "落子失败，请重试！\n";
    }
}
