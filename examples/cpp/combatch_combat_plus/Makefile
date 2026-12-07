CXX      ?= clang++
CXXFLAGS ?= -O2 -std=gnu++14 -fPIC -Wall -Wextra -Wno-deprecated-declarations
INCLUDES  = -I../../../include
LDFLAGS   = -shared

TARGET = libcombatch_combat_plus.so
SRCS   = src/CombatchCombat.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
