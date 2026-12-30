CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = utility_program
SOURCES = main.cpp utility_functions.cpp

all: $(TARGET)

$(TARGET): $(SOURCES) utility_functions.h
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
