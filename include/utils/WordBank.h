//
// Created by Detcho Williams on 4/22/26.
//

#pragma once

#include <map>
#include <string>
#include <vector>

class WordBank {
private:
    std::map<std::string, std::vector<std::string>> categories;

public:
    WordBank();

    std::vector<std::string> getCategories() const;
    std::vector<std::string> getWordsInCategory(const std::string& category) const;
    std::string getRandomCategory() const;
    std::string getRandomWord(const std::string& category) const;
};
