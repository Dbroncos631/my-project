//
// Created by Detcho Williams on 4/22/26.
//

#include "core/HumanPlayer.h"

#include <iostream>
#include <string>

HumanPlayer::HumanPlayer(const std::string& name)
    : Player(name) {}

std::string HumanPlayer::giveClue(
    const std::string& category,
    const std::string& secretWord,
    const std::vector<std::string>& previousClues
) {
    std::string clue;

    std::cout << "Enter your clue: ";
    std::getline(std::cin, clue);

    while (clue.empty()) {
        std::cout << "Clue cannot be empty. Enter your clue: ";
        std::getline(std::cin, clue);
    }

    return clue;
}
