//
// Created by Detcho Williams on 4/22/26.
//

#include "core/AIPlayer.h"

AIPlayer::AIPlayer(const std::string& name, ClueStrategy* strat)
    : Player(name), strategy(strat) {}

std::string AIPlayer::giveClue(
    const std::string& category,
    const std::string& secretWord,
    const std::vector<std::string>& previousClues
) {
    return strategy->generateClue(category, secretWord, previousClues, isChameleon);
}
