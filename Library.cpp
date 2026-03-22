#include "Library.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cctype>

void Library::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    games.clear();
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        // Format: Title|Publisher|Genre|Hours|Price|Year
        size_t pos1 = line.find('|');
        if (pos1 == std::string::npos) continue;
        std::string title = line.substr(0, pos1);

        size_t pos2 = line.find('|', pos1 + 1);
        if (pos2 == std::string::npos) continue;
        std::string publisher = line.substr(pos1 + 1, pos2 - pos1 - 1);

        size_t pos3 = line.find('|', pos2 + 1);
        if (pos3 == std::string::npos) continue;
        std::string genre = line.substr(pos2 + 1, pos3 - pos2 - 1);

        size_t pos4 = line.find('|', pos3 + 1);
        if (pos4 == std::string::npos) continue;
        float hours = std::stof(line.substr(pos3 + 1, pos4 - pos3 - 1));

        size_t pos5 = line.find('|', pos4 + 1);
        if (pos5 == std::string::npos) continue;
        float price = std::stof(line.substr(pos4 + 1, pos5 - pos4 - 1));

        int year = std::stoi(line.substr(pos5 + 1));

        Game game(title, publisher, genre, hours, price, year);
        insertSorted(game);
    }
    file.close();
}

void Library::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    for (const auto& game : games) {
        file << game.title << "|" << game.publisher << "|" << game.genre << "|"
             << game.hoursPlayed << "|" << game.price << "|" << game.year << std::endl;
    }
    file.close();
}

void Library::insertSorted(const Game& game) {
    auto comp = [this](const Game& a, const Game& b) {
        switch(sortBy) {
            case TITLE: return a.title < b.title;
            case YEAR: return a.year < b.year;
            case PRICE: return a.price < b.price;
            default: return a.title < b.title;
        }
    };
    auto it = std::lower_bound(games.begin(), games.end(), game, comp);
    games.insert(it, game);
}

void Library::findGame(const std::string& titlePart) const {
    bool found = false;
    for (const auto& game : games) {
        // Case insensitive search
        std::string titleLower = game.title;
        std::string partLower = titlePart;
        std::transform(titleLower.begin(), titleLower.end(), titleLower.begin(), ::tolower);
        std::transform(partLower.begin(), partLower.end(), partLower.begin(), ::tolower);
        if (titleLower.find(partLower) != std::string::npos) {
            printGame(game);
            found = true;
        }
    }
    if (!found) {
        std::cout << "No games found containing \"" << titlePart << "\" in the title." << std::endl;
    }
}

void Library::findGenre(const std::string& genre) const {
    bool found = false;
    for (const auto& game : games) {
        if (game.genre == genre) {
            printGame(game);
            found = true;
        }
    }
    if (!found) {
        std::cout << "No games found in genre \"" << genre << "\"." << std::endl;
    }
}

void Library::remove(const std::string& title, int year) {
    auto it = std::find_if(games.begin(), games.end(), [&](const Game& g) {
        return g.title == title && g.year == year;
    });
    if (it != games.end()) {
        games.erase(it);
        std::cout << "Game removed: " << title << " (" << year << ")" << std::endl;
    } else {
        std::cout << "Game not found: " << title << " (" << year << ")" << std::endl;
    }
}

void Library::printAll() const {
    if (games.empty()) {
        std::cout << "Library is empty." << std::endl;
        return;
    }
    for (const auto& game : games) {
        printGame(game);
    }
}

void Library::pushFront(const Game& game) {
    games.push_front(game);
}

void Library::pushBack(const Game& game) {
    games.push_back(game);
}

void Library::setSortBy(SortBy sb) {
    sortBy = sb;
}

// Helper function to print a game
void Library::printGame(const Game& game) const {
    std::cout << std::left << std::setw(30) << "Title:" << game.title << std::endl;
    std::cout << std::left << std::setw(30) << "Publisher:" << game.publisher << std::endl;
    std::cout << std::left << std::setw(30) << "Genre:" << game.genre << std::endl;
    std::cout << std::left << std::setw(30) << "Hours Played:" << game.hoursPlayed << std::endl;
    std::cout << std::left << std::setw(30) << "Price:" << "$" << std::fixed << std::setprecision(2) << game.price << std::endl;
    std::cout << std::left << std::setw(30) << "Year:" << game.year << std::endl;
    std::cout << std::string(50, '-') << std::endl;
}