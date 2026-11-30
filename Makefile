CC = cc
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Wconversion

TARGET = build/syspulse
SOURCES = src/main.c src/terminal.c \
          src/monitor/monitor.c \
          src/monitor/system.c \
          src/monitor/memory.c \
          src/monitor/disk.c \
          src/monitor/network.c \
          src/monitor/runtime.c \
		  src/monitor/cpu.c
OBJECTS = $(SOURCES:src/%.c=build/%.o)
DEPS = $(OBJECTS:.o=.d)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(LDFLAGS) $(OBJECTS) $(LDLIBS) -o $@
	
build/%.o: src/%.c | build
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

-include $(DEPS)
