# COMP 205 - Project_3: Recursion Lab
#   make        -> programı derler
#   make clean  -> .o dosyalarını ve programı siler

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = recursion_lab
OBJS     = main.o recursion.o iterative.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp recursion.h iterative.h
	$(CXX) $(CXXFLAGS) -c main.cpp

recursion.o: recursion.cpp recursion.h
	$(CXX) $(CXXFLAGS) -c recursion.cpp

iterative.o: iterative.cpp iterative.h recursion.h
	$(CXX) $(CXXFLAGS) -c iterative.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
