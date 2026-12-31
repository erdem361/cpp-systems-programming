# COMP 205 - Project_5: Dynamic Integer Library and Prime Sieve
#   make        -> primes programını derler
#   make clean  -> .o dosyalarını ve programı siler

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = primes
OBJS     = main.o dynarray.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp dynarray.h
	$(CXX) $(CXXFLAGS) -c main.cpp

dynarray.o: dynarray.cpp dynarray.h
	$(CXX) $(CXXFLAGS) -c dynarray.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
