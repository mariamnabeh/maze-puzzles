CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

pacman: src/main.cpp src/*.h
	$(CXX) $(CXXFLAGS) -o pacman src/main.cpp

test: pacman
	./pacman --test

bench: pacman
	./pacman --bench

GUI_LIBS := $(shell pkg-config --libs raylib)
GUI_CFLAGS := $(shell pkg-config --cflags raylib)

pacman-gui: src/RaylibMain.cpp src/*.h
	$(CXX) $(CXXFLAGS) $(GUI_CFLAGS) -o pacman-gui.exe src/RaylibMain.cpp $(GUI_LIBS)

clean:
	rm -f pacman pacman.exe pacman-gui.exe

.PHONY: test bench clean
