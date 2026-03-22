#ifndef GAME_H
#define GAME_H

#include <string>

struct Game {
    std::string title;
    std::string publisher;
    std::string genre;
    float hoursPlayed;
    float price;
    int year;

    // Constructor
    Game(const std::string& t = "", const std::string& p = "", const std::string& g = "",
         float h = 0.0f, float pr = 0.0f, int y = 0)
        : title(t), publisher(p), genre(g), hoursPlayed(h), price(pr), year(y) {}

    // For sorting by title
    bool operator<(const Game& other) const {
        return title < other.title;
    }
};

#endif // GAME_H