#include <iostream>
#include <string>
#include <limits>
#include "Library.h"

void displayMenu() {
    std::cout << "\n=== Game Library Menu ===" << std::endl;
    std::cout << "1. Load library from file" << std::endl;
    std::cout << "2. Save library to file" << std::endl;
    std::cout << "3. Add game (sorted)" << std::endl;
    std::cout << "4. Add game to front" << std::endl;
    std::cout << "5. Add game to back" << std::endl;
    std::cout << "6. Find games by title part" << std::endl;
    std::cout << "7. Find games by genre" << std::endl;
    std::cout << "8. Remove game" << std::endl;
    std::cout << "9. Print all games" << std::endl;
    std::cout << "10. Exit" << std::endl;
    std::cout << "Enter your choice: ";
}

Game getGameFromUser() {
    std::string title, publisher, genre;
    float hours, price;
    int year;

    std::cout << "Enter title: ";
    std::getline(std::cin, title);

    std::cout << "Enter publisher: ";
    std::getline(std::cin, publisher);

    std::cout << "Enter genre: ";
    std::getline(std::cin, genre);

    std::cout << "Enter hours played: ";
    std::cin >> hours;

    std::cout << "Enter price: ";
    std::cin >> price;

    std::cout << "Enter year: ";
    std::cin >> year;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear buffer

    return Game(title, publisher, genre, hours, price, year);
}

int main() {
    Library lib;
    int choice;
    std::string filename = "games.txt"; // Default filename

    // Prompt for sorting method
    std::cout << "Choose sorting method for insert_sorted:" << std::endl;
    std::cout << "1. By Title" << std::endl;
    std::cout << "2. By Year" << std::endl;
    std::cout << "3. By Price" << std::endl;
    std::cout << "Enter choice (1-3): ";
    int sortChoice;
    std::cin >> sortChoice;
    Library::SortBy sb;
    switch(sortChoice) {
        case 1: sb = Library::TITLE; break;
        case 2: sb = Library::YEAR; break;
        case 3: sb = Library::PRICE; break;
        default: sb = Library::TITLE; std::cout << "Invalid choice, defaulting to Title." << std::endl;
    }
    lib.setSortBy(sb);
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear buffer

    do {
        displayMenu();
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear buffer

        switch (choice) {
            case 1: {
                std::cout << "Enter filename to load from (default: games.txt): ";
                std::string fname;
                std::getline(std::cin, fname);
                if (!fname.empty()) filename = fname;
                lib.loadFromFile(filename);
                std::cout << "Library loaded from " << filename << std::endl;
                break;
            }
            case 2: {
                std::cout << "Enter filename to save to (default: games.txt): ";
                std::string fname;
                std::getline(std::cin, fname);
                if (!fname.empty()) filename = fname;
                lib.saveToFile(filename);
                std::cout << "Library saved to " << filename << std::endl;
                break;
            }
            case 3: {
                Game g = getGameFromUser();
                lib.insertSorted(g);
                std::cout << "Game added and sorted." << std::endl;
                break;
            }
            case 4: {
                Game g = getGameFromUser();
                lib.pushFront(g);
                std::cout << "Game added to front." << std::endl;
                break;
            }
            case 5: {
                Game g = getGameFromUser();
                lib.pushBack(g);
                std::cout << "Game added to back." << std::endl;
                break;
            }
            case 6: {
                std::cout << "Enter part of the title to search: ";
                std::string part;
                std::getline(std::cin, part);
                lib.findGame(part);
                break;
            }
            case 7: {
                std::cout << "Enter genre to search: ";
                std::string genre;
                std::getline(std::cin, genre);
                lib.findGenre(genre);
                break;
            }
            case 8: {
                std::cout << "Enter title to remove: ";
                std::string title;
                std::getline(std::cin, title);
                std::cout << "Enter year: ";
                int year;
                std::cin >> year;
                std::cin.ignore();
                lib.remove(title, year);
                break;
            }
            case 9: {
                lib.printAll();
                break;
            }
            case 10: {
                std::cout << "Exiting..." << std::endl;
                break;
            }
            default: {
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
            }
        }
    } while (choice != 10);

    return 0;
}