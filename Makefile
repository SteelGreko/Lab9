CC = gcc
CFLAGS = -Wall -Wextra -pedantic
TARGET = bin/gauss

.PHONY: all test clean

all:
	mkdir -p bin
	$(CC) $(CFLAGS) src/*c -o $(TARGET) -lm

test: all
	$(TARGET) dane/A dane/b

clean:
	rm -rf bin
