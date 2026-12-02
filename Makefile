CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -g

SRCS = fcomp.cpp diff.cpp backward.cpp
OBJS = $(SRCS:.cpp=.o)

all: fcomp

fcomp: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

fcomp.o: fcomp.cpp fcomp.hpp diff.hpp
diff.o: diff.cpp diff.hpp
backward.o: backward.cpp backward.hpp

clean:
	rm -f fcomp $(OBJS)

.PHONY: all clean
