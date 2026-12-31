CXX       = clang++
CXXFLAGS ?= -O2 -std=gnu++14 -stdlib=libc++ -fPIC -Wall -Wextra -Wno-deprecated-declarations
BOOST_INCLUDE_DIR ?=
INCLUDES  = -I../../../include $(if $(BOOST_INCLUDE_DIR),-I$(BOOST_INCLUDE_DIR))
CPPFLAGS += -DCAVER_MOD_SUPPORT=1
LDFLAGS   = -stdlib=libc++ -shared

TARGET = libcombatch_combat_plus.so
SRCS   = src/CombatchCombat.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) $(INCLUDES) $(SRCS) $(LDFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
