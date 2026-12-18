CXX ?= g++
CPPFLAGS += -Iinclude
CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -MMD -MP
SFML_LIBS ?= -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))
TARGET := bin/tower_defense

.PHONY: all test clean
all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) $^ -o $@ $(SFML_LIBS)

build/%.o: src/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

bin/map_tests: tests/map_tests.cpp src/map.cpp include/map.hpp
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) -std=c++17 -Wall -Wextra -Wpedantic tests/map_tests.cpp src/map.cpp -o $@

test: bin/map_tests
	./bin/map_tests

clean:
	rm -rf build bin

-include $(OBJ:.o=.d)
