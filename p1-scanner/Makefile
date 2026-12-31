# Author: Nathan Rose

CXX = g++
CXXFLAGS = -std=c++11 -Wall

P1: main.cpp scanner.cpp testScanner.cpp token.h scanner.h testScanner.h
	$(CXX) $(CXXFLAGS) main.cpp scanner.cpp testScanner.cpp -o P1

clean:
	/bin/rm -f P1
