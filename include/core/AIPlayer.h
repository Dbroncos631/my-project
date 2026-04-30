//
// Created by Detcho Williams on 4/22/26.
//

#pragma once

#include "Player.h"
#include "strategy/ClueStrategy.h"

#include <memory>
#include <string>
#include <vector>

class AIPlayer : public Player {
private:
    std::unique_ptr<ClueStrategy> strategy;

public:
    AIPlayer(const std::string& name, ClueStrategy* strat);

    std::string giveClue(
        const std::string& category,
        const std::string& secretWord,
        const std::vector<std::string>& previousClues
    );
};
