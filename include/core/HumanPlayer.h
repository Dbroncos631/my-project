//
// Created by Detcho Williams on 4/22/26.
//

#pragma once

#include "Player.h"

#include <string>
#include <vector>

class HumanPlayer : public Player {
public:
    HumanPlayer(const std::string& name);

    std::string giveClue(
        const std::string& category,
        const std::string& secretWord,
        const std::vector<std::string>& previousClues
    ) override;
};
