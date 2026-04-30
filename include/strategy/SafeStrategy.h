//
// Created by Detcho Williams on 4/22/26.
//

#pragma once

#include "ClueStrategy.h"

class SafeStrategy : public ClueStrategy {
public:
    std::string generateClue(
        const std::string& category,
        const std::string& secretWord,
        const std::vector<std::string>& previousClues,
        bool isChameleon
    ) override;
};
