# Game-Library

This is a C++ program that maintains a sorted linked list of games using std::list. It allows users to load/save game data from/to a file, insert games in sorted order, search by title or genre, and remove games.

## Features

- Load and save game library from/to a text file
- Insert games in sorted order by title
- Search games by partial title match
- Search games by genre
- Remove games by title and year
- Print all games in the library

## Building

Run `make` to build the executable `game_library`.

## Running

Run `./game_library` to start the interactive menu.

## File Format

The database file uses pipe-separated values:
Title|Publisher|Genre|HoursPlayed|Price|Year

Example:
The Witcher 3: Wild Hunt|CD Projekt Red|RPG|150.5|39.99|2015