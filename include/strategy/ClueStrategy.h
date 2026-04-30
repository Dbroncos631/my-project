//
// Created by Detcho Williams on 4/22/26.
//

#pragma once

#include <string>
#include <vector>

class ClueStrategy {
public:
    virtual ~ClueStrategy() = default;

    virtual std::string generateClue(
        const std::string& category,
        const std::string& secretWord,
        const std::vector<std::string>& previousClues,
        bool isChameleon
    ) = 0;
};
