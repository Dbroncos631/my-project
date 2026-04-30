//
// Created by Detcho Williams on 4/22/26.
//

#pragma once

#include <string>
#include <vector>

class Player {
protected:
    std::string name;
    bool isChameleon;

public:
    Player(const std::string& name);
    virtual ~Player() = default;

    void setChameleon(bool value);
    bool getIsChameleon() const;

    std::string getName() const;

    virtual std::string giveClue(
        const std::string& category,
        const std::string& secretWord,
        const std::vector<std::string>& previousClues
    ) = 0;
};
