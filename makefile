CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -I./include

LIB_SRCS = $(wildcard src/*.c)
LIB_OBJS = $(patsubst src/%.c,obj/src/%.o,$(LIB_SRCS))

APP_SRCS = $(wildcard apps/*.c)
BINS = $(patsubst apps/%.c,bin/%,$(APP_SRCS))

all: $(BINS)

bin/%: obj/apps/%.o $(LIB_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $^ -o $@

obj/src/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

obj/apps/%.o: apps/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj/* bin/*

.PHONY: all clean