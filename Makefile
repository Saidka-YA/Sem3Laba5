CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
SOURCES = $(wildcard src/*.cpp)
HEADERS = $(wildcard include/*.h)

map_generator: $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) -Iinclude $(SOURCES) -o $@

.PHONY: run clean
run: map_generator
	./map_generator

clean:
	rm -f map_generator
