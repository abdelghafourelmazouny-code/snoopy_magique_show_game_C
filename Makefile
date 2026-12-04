CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS ?=
SOURCES := $(wildcard src/*.c)
OBJECTS := $(SOURCES:.c=.o)
TEST_SOURCES := $(filter-out src/main.c,$(SOURCES))
TARGET := snoopy

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

tests/test_core: tests/test_core.c $(TEST_SOURCES)
	$(CC) $(CFLAGS) $^ $(LDFLAGS) -o $@

test: tests/test_core
	./tests/test_core

clean:
	rm -f $(OBJECTS) $(TARGET) tests/test_core
