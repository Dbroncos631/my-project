//
// Created by Detcho Williams on 4/22/26.
//

#include "strategy/SafeStrategy.h"

#include <cstdlib>
#include <map>
#include <string>
#include <vector>

bool alreadyUsed(const std::string& clue, const std::vector<std::string>& previousClues) {
    for (const std::string& previous : previousClues) {
        if (previous == clue) {
            return true;
        }
    }

    return false;
}

std::string chooseClue(const std::vector<std::string>& clues, const std::vector<std::string>& previousClues) {
    std::vector<std::string> available;

    for (const std::string& clue : clues) {
        if (!alreadyUsed(clue, previousClues)) {
            available.push_back(clue);
        }
    }

    if (!available.empty()) {
        return available[rand() % available.size()];
    }

    return clues[rand() % clues.size()];
}

std::map<std::string, std::vector<std::string>> buildClueMap() {
    std::map<std::string, std::vector<std::string>> clueMap;

    clueMap["Pizza"] = {"cheese", "slice", "oven", "delivery", "crust", "pepperoni", "box"};
    clueMap["Burger"] = {"bun", "grill", "patty", "fries", "lettuce", "ketchup", "pickles"};
    clueMap["Sushi"] = {"rice", "roll", "wasabi", "seaweed", "soy", "raw", "chopsticks"};
    clueMap["Taco"] = {"shell", "salsa", "spicy", "folded", "beef", "mexican", "lettuce"};
    clueMap["Pasta"] = {"noodles", "sauce", "italian", "fork", "boil", "parmesan", "spaghetti"};
    clueMap["Pancake"] = {"syrup", "breakfast", "stack", "butter", "fluffy", "griddle", "morning"};
    clueMap["Popcorn"] = {"movie", "butter", "bucket", "kernels", "salty", "snack", "cinema"};
    clueMap["Donut"] = {"glaze", "circle", "sprinkles", "bakery", "sweet", "hole", "frosting"};
    clueMap["Salad"] = {"lettuce", "green", "dressing", "bowl", "croutons", "fresh", "healthy"};
    clueMap["IceCream"] = {"cold", "cone", "scoop", "vanilla", "melt", "dessert", "freezer"};

    clueMap["Beach"] = {"sand", "waves", "sun", "towel", "shore", "vacation", "swim"};
    clueMap["Library"] = {"books", "quiet", "shelves", "reading", "study", "cards", "librarian"};
    clueMap["Airport"] = {"planes", "security", "luggage", "gate", "ticket", "travel", "passport"};
    clueMap["Hospital"] = {"doctor", "nurse", "emergency", "beds", "medicine", "care", "patient"};
    clueMap["Restaurant"] = {"menu", "waiter", "table", "dinner", "order", "kitchen", "tip"};
    clueMap["Museum"] = {"art", "history", "exhibit", "quiet", "gallery", "display", "ancient"};
    clueMap["Stadium"] = {"crowd", "seats", "scoreboard", "team", "field", "cheer", "tickets"};
    clueMap["School"] = {"class", "teacher", "desk", "homework", "bell", "students", "lunch"};
    clueMap["Theater"] = {"stage", "curtain", "tickets", "show", "seats", "actors", "lights"};
    clueMap["Hotel"] = {"lobby", "room", "checkin", "keys", "travel", "beds", "elevator"};

    clueMap["Soccer"] = {"goal", "kick", "field", "cleats", "net", "worldcup", "ball"};
    clueMap["Basketball"] = {"hoop", "court", "dribble", "orange", "dunk", "nba", "backboard"};
    clueMap["Tennis"] = {"racket", "serve", "net", "court", "match", "ball", "singles"};
    clueMap["Baseball"] = {"bat", "diamond", "pitcher", "glove", "inning", "home", "base"};
    clueMap["Hockey"] = {"ice", "puck", "stick", "goalie", "rink", "skates", "helmet"};
    clueMap["Golf"] = {"club", "green", "hole", "swing", "cart", "tee", "putt"};
    clueMap["Swimming"] = {"pool", "water", "laps", "goggles", "race", "dive", "lane"};
    clueMap["Boxing"] = {"gloves", "ring", "punch", "rounds", "bell", "champion", "fight"};
    clueMap["Football"] = {"helmet", "touchdown", "yard", "quarterback", "tackle", "field", "superbowl"};
    clueMap["Volleyball"] = {"net", "spike", "serve", "beach", "team", "block", "set"};

    clueMap["Phone"] = {"screen", "call", "pocket", "charger", "apps", "text", "camera"};
    clueMap["Backpack"] = {"straps", "school", "zipper", "carry", "books", "travel", "bag"};
    clueMap["Umbrella"] = {"rain", "handle", "open", "storm", "cover", "wet", "clouds"};
    clueMap["Camera"] = {"photo", "lens", "flash", "focus", "tripod", "memory", "picture"};
    clueMap["Wallet"] = {"cash", "cards", "pocket", "leather", "id", "money", "license"};
    clueMap["Bicycle"] = {"pedals", "wheels", "chain", "helmet", "ride", "brakes", "handlebars"};
    clueMap["Clock"] = {"time", "hands", "wall", "alarm", "tick", "hour", "minute"};
    clueMap["Laptop"] = {"keyboard", "screen", "work", "battery", "mouse", "computer", "portable"};
    clueMap["Candle"] = {"flame", "wax", "scent", "light", "burn", "holder", "match"};
    clueMap["Guitar"] = {"strings", "music", "pick", "chords", "wood", "band", "strum"};

    return clueMap;
}

std::vector<std::string> getWordsForCategory(const std::string& category) {
    if (category == "Food") {
        return {"Pizza", "Burger", "Sushi", "Taco", "Pasta", "Pancake", "Popcorn", "Donut", "Salad", "IceCream"};
    }

    if (category == "Places") {
        return {"Beach", "Library", "Airport", "Hospital", "Restaurant", "Museum", "Stadium", "School", "Theater", "Hotel"};
    }

    if (category == "Sports") {
        return {"Soccer", "Basketball", "Tennis", "Baseball", "Hockey", "Golf", "Swimming", "Boxing", "Football", "Volleyball"};
    }

    if (category == "Objects") {
        return {"Phone", "Backpack", "Umbrella", "Camera", "Wallet", "Bicycle", "Clock", "Laptop", "Candle", "Guitar"};
    }

    return {};
}

std::string SafeStrategy::generateClue(
    const std::string& category,
    const std::string& secretWord,
    const std::vector<std::string>& previousClues,
    bool isChameleon
) {
    std::map<std::string, std::vector<std::string>> clueMap = buildClueMap();

    if (isChameleon) {
        std::vector<std::string> possibleWords = getWordsForCategory(category);

        if (!possibleWords.empty()) {
            std::string guessedWord = possibleWords[rand() % possibleWords.size()];

            if (clueMap.find(guessedWord) != clueMap.end()) {
                return chooseClue(clueMap[guessedWord], previousClues);
            }
        }

        std::vector<std::string> backupClues = {
            "classic", "popular", "familiar", "everyday", "known"
        };

        return chooseClue(backupClues, previousClues);
    }

    if (clueMap.find(secretWord) != clueMap.end()) {
        return chooseClue(clueMap[secretWord], previousClues);
    }

    return category;
}


