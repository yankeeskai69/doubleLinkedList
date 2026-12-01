CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99
TARGET = main.exe
SRCS = main.c doubleLinkedList.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean debug

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c doubleLinkedList.h
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += -g -fsanitize=address,undefined
debug: clean all

clean:
	del /Q *.o $(TARGET) 2>nul
