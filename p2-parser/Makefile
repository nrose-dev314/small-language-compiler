# Author: Nathan Rose

CXX = g++
CXXFLAGS = -std=c++11 -Wall

P2: main.cpp scanner.cpp parser.cpp testTree.cpp token.h scanner.h parser.h testTree.h node.h
	$(CXX) $(CXXFLAGS) main.cpp scanner.cpp parser.cpp testTree.cpp -o P2

clean:
	/bin/rm -f P2
