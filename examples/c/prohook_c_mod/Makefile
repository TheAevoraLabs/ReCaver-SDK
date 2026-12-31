CC       ?= clang
CFLAGS   ?= -O2 -std=c11 -fPIC -Wall -Wextra
INCLUDES  = -I../../../include
LDFLAGS  ?= -shared
LDLIBS   ?= -ldl

TARGET   ?= libprohook_c_mod.so
SRCS      = src/prohook_mod.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(INCLUDES) $(SRCS) $(LDFLAGS) $(LDLIBS) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
