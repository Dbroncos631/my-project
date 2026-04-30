//
// Created by Detcho Williams on 4/22/26.
//

#pragma once

#include <string>
#include <vector>

struct PlayerInfo {
    std::string name;
    bool isChameleon;
};

struct ClueInfo {
    int playerIndex;
    std::string clue;
};

struct VoteInfo {
    int voterIndex;
    int targetIndex;
    bool runoff;
};

class Game {
private:
    std::vector<PlayerInfo> players;
    std::vector<ClueInfo> clues;
    std::vector<VoteInfo> votes;

    std::string currentCategory;
    std::string secretWord;

    int chameleonIndex;
    int groupScore;
    int chameleonScore;
    int targetScore;
    int roundNumber;

    std::string makeLowercase(std::string text) const;
    bool clueWasUsed(const std::string& clue) const;
    bool clueMatchesSecretWord(const std::string& clue) const;

public:
    Game();

    void setupPlayers(int playerCount);
    void setTargetScore(int score);
    void startRound();

    std::string submitHumanClue(const std::string& clue);
    std::vector<std::string> generateNpcClues();

    std::string getNpcCase(int voterIndex);
    int getNpcVote(int voterIndex) const;
    int getNpcRunoffVote(int voterIndex, const std::vector<int>& tiedPlayers) const;
    int scoreSuspicion(int playerIndex) const;

    void castHumanVote(int targetIndex);
    void castHumanRunoffVote(int targetIndex, const std::vector<int>& tiedPlayers);

    int getVoteWinner(const std::vector<VoteInfo>& voteList) const;
    std::vector<int> getTiedPlayers(const std::vector<VoteInfo>& voteList, int winnerIndex) const;
    void finishRoundWithAccused(int accusedIndex);
    void chameleonEscapes();

    const std::vector<PlayerInfo>& getPlayers() const;
    const std::vector<ClueInfo>& getClues() const;
    const std::vector<VoteInfo>& getVotes() const;

    std::string getCurrentCategory() const;
    std::string getSecretWord() const;
    int getChameleonIndex() const;
    int getGroupScore() const;
    int getChameleonScore() const;
    int getTargetScore() const;
    int getRoundNumber() const;
    bool isGameOver() const;
};






