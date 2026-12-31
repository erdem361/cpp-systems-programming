# COMP 205 - Project_4: Student Records and Grading System
#   make        -> builds the executable
#   make clean  -> removes object files and executable

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET   = grading
OBJS     = main.o student.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp student.h
	$(CXX) $(CXXFLAGS) -c main.cpp

student.o: student.cpp student.h
	$(CXX) $(CXXFLAGS) -c student.cpp

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
