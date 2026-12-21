CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

# Terminal version
pacman: src/main.cpp src/*.h
	$(CXX) $(CXXFLAGS) -o pacman src/main.cpp

# Automated checks (maze validity, BFS ghosts, scoring, lives, win / game over ...)
pacman-tests: src/Tests.cpp src/*.h
	$(CXX) $(CXXFLAGS) -o pacman-tests src/Tests.cpp

test: pacman-tests
	./pacman-tests

# Graphical version (raylib)
GUI_LIBS := $(shell pkg-config --libs raylib)
GUI_CFLAGS := $(shell pkg-config --cflags raylib)

pacman-gui: src/RaylibMain.cpp src/*.h
	$(CXX) $(CXXFLAGS) $(GUI_CFLAGS) -o pacman-gui.exe src/RaylibMain.cpp $(GUI_LIBS)

clean:
	rm -f pacman pacman.exe pacman-tests pacman-tests.exe pacman-gui.exe

.PHONY: test clean
