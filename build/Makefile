# Compiler and flags
CXX = g++
CXXFLAGS = -O2 -Wall -Wno-missing-braces -I../include/ -I../include/box2d
LDFLAGS = -L../lib/ -lraylib -lopengl32 -lgdi32 -lwinmm -L../lib/ -lbox2d

# Source files and output executable
SRC = ../src/main.cpp ../src/Player.cpp ../src/enemies.cpp ../src/Powers.cpp ../src/levelhandler.cpp ../src/difficultyhandler.cpp
OUT = SimplySurvive.exe

# Default target
default:
	$(CXX) $(SRC) -o $(OUT) $(CXXFLAGS) $(LDFLAGS)