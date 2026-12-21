CC = gcc

LDLIBS = -lncurses

TARGET = build/tetris

SRCS = main.c \
       src/board.c \
       src/game_logic.c \
       src/piece.c \
       src/renderer.c \
	   src/menu.c \
	   src/server.c \
	   src/connection.c \
	   src/client.c \
	   src/player.c \
	   src/action_queue.c

OBJS = $(SRCS:%.c=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDLIBS)

build/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean