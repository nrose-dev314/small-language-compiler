# Author: Nathan Rose

CXX = g++
CXXFLAGS = -std=c++11 -Wall

P3: main.cpp scanner.cpp parser.cpp testTree.cpp staticSemantics.cpp token.h scanner.h parser.h testTree.h node.h staticSemantics.h
	$(CXX) $(CXXFLAGS) main.cpp scanner.cpp parser.cpp testTree.cpp staticSemantics.cpp -o P3

clean:
	/bin/rm -f P3
