CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
LDFLAGS = -lncurses
SRC = src/game_of_life.c
TARGET = game_of_life

.PHONY: all clean style static check run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)

style:
	clang-format -n $(SRC)

static:
	cppcheck --enable=all --suppress=missingIncludeSystem src/

check: style static all

run: all
	./$(TARGET) < src/glider.txt
