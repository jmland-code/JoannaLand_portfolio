CXX = clang++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -g `sdl2-config --cflags`
LDFLAGS = `sdl2-config --libs`

SRC = \
    Controller/main.cpp \
    Model/build.cpp \
    Model/maze.cpp \
    View/sdl.cpp

OBJ = $(SRC:.cpp=.o)

EXEC = main

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(OBJ) -o $(EXEC) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(EXEC)
	./$(EXEC)

clean:
	rm -f $(OBJ) $(EXEC)


tar:
	tar -cvf Project3.tar .
