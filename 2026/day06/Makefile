CXX = g++
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra

all: part1.exe part2.exe

%.exe: %.cpp ../../common.h
	$(CXX) $(CXXFLAGS) $< -o $@

run1: part1.exe
	./part1.exe

run2: part2.exe
	./part2.exe

clean:
	del /Q *.exe

.PHONY: all run1 run2 clean