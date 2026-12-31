# COMP 205 - Project_1: Number Analyzer and Bit Calculator
#   make        -> builds the program
#   make clean  -> removes object files and the executable

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = analyzer
OBJS     = main.o analyzer.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp analyzer.h
	$(CXX) $(CXXFLAGS) -c main.cpp

analyzer.o: analyzer.cpp analyzer.h
	$(CXX) $(CXXFLAGS) -c analyzer.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
