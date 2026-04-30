//
// Created by Detcho Williams on 4/22/26.
//

#include "core/Player.h"

Player::Player(const std::string& name)
    : name(name), isChameleon(false) {}

void Player::setChameleon(bool value) {
    isChameleon = value;
}

bool Player::getIsChameleon() const {
    return isChameleon;
}

std::string Player::getName() const {
    return name;
}