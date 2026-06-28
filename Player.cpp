#include "Player.h"
#include <iostream>
#include <limits>

Player::Player(CellState mark) : mark_(mark) {}

CellState Player::getMark() const {
    return mark_;
}

HumanPlayer::HumanPlayer(CellState mark) : Player(mark) {}

std::pair<int, int> HumanPlayer::play(const Board& board) {
    // 循环直到玩家输入合法的坐标
    int row = -1, col = -1;

    while (true) {
        std::cout << "玩家 " << (mark_ == CellState::X ? 'X' : 'O')
                  << " - 请输入行号 (0-2) 和列号 (0-2)，用空格分隔：";

        if (!(std::cin >> row >> col)) {
            // 输入非数字，清理输入流
            std::cout << "输入无效，请输入数字！\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        // 检查坐标是否在棋盘范围内且格子为空
        if (!board.isInside(row, col)) {
            std::cout << "坐标超出范围 [0, 2]，请重新输入！\n";
            continue;
        }

        if (!board.isEmpty(row, col)) {
            std::cout << "该位置已被占用，请选择其他位置！\n";
            continue;
        }

        // 输入合法，跳出循环
        break;
    }

    return { row, col };
}

AIPlayer::AIPlayer(CellState mark) : Player(mark) {}

std::pair<int, int> AIPlayer::play(const Board& board) {
    // 简单 AI：从左到右、从上到下寻找第一个空格
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            if (board.isEmpty(row, col)) {
                return { row, col };
            }
        }
    }

    // 防御性编程：棋盘已满时返回无效坐标（理论上不会到达这里）
    return { -1, -1 };
}
