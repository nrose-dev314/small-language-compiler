# Author: Nathan Rose

CXX = g++
CXXFLAGS = -std=c++11 -Wall

P4: main.cpp scanner.cpp parser.cpp testTree.cpp staticSemantics.cpp generator.cpp token.h scanner.h parser.h testTree.h node.h staticSemantics.h generator.h
	$(CXX) $(CXXFLAGS) main.cpp scanner.cpp parser.cpp testTree.cpp staticSemantics.cpp generator.cpp -o P4
	cp P4 comp
	cp P4 compile

clean:
	/bin/rm -f P4 comp compile
