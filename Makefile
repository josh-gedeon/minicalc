CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
LDLIBS = -lm

TARGET = minicalc
SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) $(LDLIBS) -o $(TARGET)

src/%.o: src/%.c $(wildcard include/*.h)
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	bash tests/test_minicalc.sh

clean:
	rm -f $(OBJ) $(TARGET)
