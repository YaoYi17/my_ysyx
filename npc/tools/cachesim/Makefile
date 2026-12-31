CXX      ?= g++
CXXFLAGS ?= -O3 -std=c++17 -Wall -Wextra -Wpedantic

OFFSET_BITS ?= 4
INDEX_BITS  ?= 1
TRACE       ?= traces/microbench-test.bin

DEFS   := -DOFFSET_BITS=$(OFFSET_BITS) -DINDEX_BITS=$(INDEX_BITS)
TARGET := cachesim
SRCS   := cachesim_simple.cpp

all: $(TARGET)

$(TARGET): $(SRCS) FORCE
	$(CXX) $(CXXFLAGS) $(DEFS) -o $@ $(SRCS)

run: $(TARGET)
	./$(TARGET) $(TRACE)

clean:
	rm -f $(TARGET)

FORCE:

.PHONY: all run clean FORCE
