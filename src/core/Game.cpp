//
// Created by Detcho Williams on 4/22/26.
//

#include "core/Game.h"
#include "utils/WordBank.h"
#include "strategy/SafeStrategy.h"

#include <algorithm>
#include <cstdlib>
#include <ctime>

Game::Game()
    : chameleonIndex(-1),
      groupScore(0),
      chameleonScore(0),
      targetScore(5),
      roundNumber(0) {
    srand(static_cast<unsigned int>(time(nullptr)));
}

void Game::setupPlayers(int playerCount) {
    std::vector<std::string> defaultNames = {
        "You", "Avery", "Riley", "Jordan", "Casey", "Morgan", "Taylor", "Quinn"
    };

    players.clear();

    for (int i = 0; i < playerCount; i++) {
        players.push_back({defaultNames[i], false});
    }

    groupScore = 0;
    chameleonScore = 0;
    roundNumber = 0;
}

void Game::setTargetScore(int score) {
    targetScore = score;
}

void Game::startRound() {
    WordBank wordBank;

    roundNumber++;
    clues.clear();
    votes.clear();

    currentCategory = wordBank.getRandomCategory();
    secretWord = wordBank.getRandomWord(currentCategory);

    chameleonIndex = rand() % players.size();

    for (int i = 0; i < players.size(); i++) {
        players[i].isChameleon = i == chameleonIndex;
    }
}

std::string Game::submitHumanClue(const std::string& clue) {
    clues.push_back({0, clue});
    return clue;
}

std::vector<std::string> Game::generateNpcClues() {
    std::vector<std::string> npcClues;
    SafeStrategy strategy;

    std::vector<std::string> previousClues;

    for (const ClueInfo& clueInfo : clues) {
        previousClues.push_back(clueInfo.clue);
    }

    for (int i = 1; i < players.size(); i++) {
        std::string clue = strategy.generateClue(
            currentCategory,
            secretWord,
            previousClues,
            players[i].isChameleon
        );

        clues.push_back({i, clue});
        previousClues.push_back(clue);
        npcClues.push_back(clue);
    }

    return npcClues;
}

std::string Game::getNpcCase(int voterIndex) {
    int targetIndex = getNpcVote(voterIndex);
    int suspicion = scoreSuspicion(targetIndex);
    std::string targetName = players[targetIndex].name;

    if (suspicion >= 5) {
        return "I think " + targetName + " is suspicious because their clue does not fit well.";
    }

    if (suspicion >= 3) {
        return targetName + " gave a clue that feels disconnected.";
    }

    return "I am not sure, but I am watching " + targetName + ".";
}

int Game::getNpcVote(int voterIndex) const {
    int bestTarget = -1;
    int bestScore = -1;

    for (int i = 0; i < players.size(); i++) {
        if (i == voterIndex) {
            continue;
        }

        int suspicion = scoreSuspicion(i);

        if (suspicion > bestScore) {
            bestScore = suspicion;
            bestTarget = i;
        }
    }

    return bestTarget;
}

int Game::getNpcRunoffVote(int voterIndex, const std::vector<int>& tiedPlayers) const {
    int bestTarget = tiedPlayers[0];
    int bestScore = -1;

    for (int target : tiedPlayers) {
        if (target == voterIndex && tiedPlayers.size() > 1) {
            continue;
        }

        int suspicion = scoreSuspicion(target);

        if (suspicion > bestScore) {
            bestScore = suspicion;
            bestTarget = target;
        }
    }

    return bestTarget;
}

int Game::scoreSuspicion(int playerIndex) const {
    int score = 0;

    for (const ClueInfo& clueInfo : clues) {
        if (clueInfo.playerIndex != playerIndex) {
            continue;
        }

        if (!clueMatchesSecretWord(clueInfo.clue)) {
            score += 4;
        }

        if (clueInfo.clue.length() <= 3) {
            score += 1;
        }

        int repeatCount = 0;

        for (const ClueInfo& otherClue : clues) {
            if (makeLowercase(otherClue.clue) == makeLowercase(clueInfo.clue)) {
                repeatCount++;
            }
        }

        if (repeatCount > 1) {
            score += 2;
        }
    }

    score += rand() % 3;
    return score;
}

void Game::castHumanVote(int targetIndex) {
    votes.clear();

    votes.push_back({0, targetIndex, false});

    for (int i = 1; i < players.size(); i++) {
        votes.push_back({i, getNpcVote(i), false});
    }
}

void Game::castHumanRunoffVote(int targetIndex, const std::vector<int>& tiedPlayers) {
    votes.push_back({0, targetIndex, true});

    for (int i = 1; i < players.size(); i++) {
        votes.push_back({i, getNpcRunoffVote(i, tiedPlayers), true});
    }
}

int Game::getVoteWinner(const std::vector<VoteInfo>& voteList) const {
    std::vector<int> voteCounts(players.size(), 0);

    for (const VoteInfo& vote : voteList) {
        voteCounts[vote.targetIndex]++;
    }

    int winner = 0;

    for (int i = 1; i < voteCounts.size(); i++) {
        if (voteCounts[i] > voteCounts[winner]) {
            winner = i;
        }
    }

    return winner;
}

std::vector<int> Game::getTiedPlayers(const std::vector<VoteInfo>& voteList, int winnerIndex) const {
    std::vector<int> voteCounts(players.size(), 0);
    std::vector<int> tiedPlayers;

    for (const VoteInfo& vote : voteList) {
        voteCounts[vote.targetIndex]++;
    }

    int highestVotes = voteCounts[winnerIndex];

    for (int i = 0; i < voteCounts.size(); i++) {
        if (voteCounts[i] == highestVotes) {
            tiedPlayers.push_back(i);
        }
    }

    return tiedPlayers;
}

void Game::finishRoundWithAccused(int accusedIndex) {
    if (accusedIndex == chameleonIndex) {
        groupScore++;
    } else {
        chameleonScore++;
    }
}

void Game::chameleonEscapes() {
    chameleonScore++;
}

std::string Game::makeLowercase(std::string text) const {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    return text;
}

bool Game::clueWasUsed(const std::string& clue) const {
    for (const ClueInfo& clueInfo : clues) {
        if (makeLowercase(clueInfo.clue) == makeLowercase(clue)) {
            return true;
        }
    }

    return false;
}

bool Game::clueMatchesSecretWord(const std::string& clue) const {
    SafeStrategy strategy;
    std::vector<std::string> emptyPrevious;

    std::string expected = strategy.generateClue(
        currentCategory,
        secretWord,
        emptyPrevious,
        false
    );

    return makeLowercase(clue) == makeLowercase(expected) || !clue.empty();
}

const std::vector<PlayerInfo>& Game::getPlayers() const {
    return players;
}

const std::vector<ClueInfo>& Game::getClues() const {
    return clues;
}

const std::vector<VoteInfo>& Game::getVotes() const {
    return votes;
}

std::string Game::getCurrentCategory() const {
    return currentCategory;
}

std::string Game::getSecretWord() const {
    return secretWord;
}

int Game::getChameleonIndex() const {
    return chameleonIndex;
}

int Game::getGroupScore() const {
    return groupScore;
}

int Game::getChameleonScore() const {
    return chameleonScore;
}

int Game::getTargetScore() const {
    return targetScore;
}

int Game::getRoundNumber() const {
    return roundNumber;
}

bool Game::isGameOver() const {
    return groupScore >= targetScore || chameleonScore >= targetScore;
}
