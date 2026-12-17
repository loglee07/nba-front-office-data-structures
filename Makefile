CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -g

# Everything except main.cpp is shared by the program and the tests.
SHARED = Player.cpp Team.cpp PlayerDatabase.cpp RosterHistory.cpp RatingTree.cpp \
         FreeAgentHeap.cpp TradeNetwork.cpp TradeRequest.cpp RosterManager.cpp
HEADERS = $(SHARED:.cpp=.h)

.PHONY: all run test clean

all: nba_tool

nba_tool: main.cpp $(SHARED) $(HEADERS)
	$(CXX) $(CXXFLAGS) main.cpp $(SHARED) -o $@

run_tests: tests/tests.cpp $(SHARED) $(HEADERS)
	$(CXX) $(CXXFLAGS) tests/tests.cpp $(SHARED) -o $@

run: nba_tool
	./nba_tool

test: run_tests
	./run_tests

clean:
	rm -rf nba_tool run_tests nba_tool.dSYM run_tests.dSYM
