CXX      ?= g++
CXXFLAGS ?= -O3 -std=c++17 -Wall -Wextra -Wpedantic

PHT_BITS ?= 6
TRACE    ?= traces/microbench-test.btrace

DEFS   := -DPHT_BITS=$(PHT_BITS)
TARGET := branchsim
SRCS   := branchsim_simple.cpp

all: $(TARGET)

$(TARGET): $(SRCS) FORCE
	$(CXX) $(CXXFLAGS) $(DEFS) -o $@ $(SRCS)

run: $(TARGET)
	./$(TARGET) $(TRACE)

clean:
	rm -f $(TARGET)

FORCE:

.PHONY: all run clean FORCE
