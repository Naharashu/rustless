CXX ?= g++
CXXFLAGS ?= -g1 -O2 -march=x86-64 -mtune=generic -std=c++23

SRCS     := $(wildcard src/*.cpp)
BINS     := $(patsubst src/%.cpp,bin/%,$(SRCS))

all: $(BINS)

bin/%: src/%.cpp | bin
	$(CXX) $(CXXFLAGS) $< -o $@

bin:
	mkdir -p bin

clean:
	rm -rf bin



.PHONY: all clean