#ifndef LIBRARY_H
#define LIBRARY_H

#include <list>
#include <string>
#include "Game.h"

class Library {
public:
    enum SortBy { TITLE, YEAR, PRICE };

private:
    std::list<Game> games;
    SortBy sortBy = TITLE;

public:
    // Load games from file
    void loadFromFile(const std::string& filename);

    // Save games to file
    void saveToFile(const std::string& filename) const;

    // Insert game in sorted order by title
    void insertSorted(const Game& game);

    // Find games containing the string in title
    void findGame(const std::string& titlePart) const;

    // Find all games of a specific genre
    void findGenre(const std::string& genre) const;

    // Remove game by title and year
    void remove(const std::string& title, int year);

    // Print all games
    void printAll() const;

    // Push front
    void pushFront(const Game& game);

    // Push back
    void pushBack(const Game& game);

    // Set sorting method
    void setSortBy(SortBy sb);

    // Get size
    size_t size() const { return games.size(); }

private:
    // Helper to print a single game
    void printGame(const Game& game) const;
};

#endif // LIBRARY_H