CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

OBJ = main.o Library.o
TARGET = game_library

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

main.o: main.cpp Library.h Game.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Library.o: Library.cpp Library.h Game.h
	$(CXX) $(CXXFLAGS) -c Library.cpp

clean:
	rm -f $(OBJ) $(TARGET)