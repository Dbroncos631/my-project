//
// Created by Detcho Williams on 4/22/26.
//

#include "utils/WordBank.h"

#include <cstdlib>
#include <stdexcept>

WordBank::WordBank() {
    categories["Food"] = {
        "Pizza", "Burger", "Sushi", "Taco", "Pasta",
        "Pancake", "Popcorn", "Donut", "Salad", "IceCream"
    };

    categories["Places"] = {
        "Beach", "Library", "Airport", "Hospital", "Restaurant",
        "Museum", "Stadium", "School", "Theater", "Hotel"
    };

    categories["Sports"] = {
        "Soccer", "Basketball", "Tennis", "Baseball", "Hockey",
        "Golf", "Swimming", "Boxing", "Football", "Volleyball"
    };

    categories["Objects"] = {
        "Phone", "Backpack", "Umbrella", "Camera", "Wallet",
        "Bicycle", "Clock", "Laptop", "Candle", "Guitar"
    };
}

std::vector<std::string> WordBank::getCategories() const {
    std::vector<std::string> result;

    for (const auto& pair : categories) {
        result.push_back(pair.first);
    }

    return result;
}

std::vector<std::string> WordBank::getWordsInCategory(const std::string& category) const {
    auto it = categories.find(category);

    if (it == categories.end()) {
        throw std::runtime_error("Category not found.");
    }

    return it->second;
}

std::string WordBank::getRandomCategory() const {
    std::vector<std::string> categoryList = getCategories();

    if (categoryList.empty()) {
        throw std::runtime_error("No categories available.");
    }

    return categoryList[rand() % categoryList.size()];
}

std::string WordBank::getRandomWord(const std::string& category) const {
    std::vector<std::string> words = getWordsInCategory(category);

    if (words.empty()) {
        throw std::runtime_error("No words available in category.");
    }

    return words[rand() % words.size()];
}

