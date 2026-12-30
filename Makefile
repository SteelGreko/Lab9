CC = gcc
CFLAGS = -Wall -Wextra -pedantic
TARGET = bin/gauss

.PHONY: all test clean

all:
	mkdir -p bin
	$(CC) $(CFLAGS) src/*c -o $(TARGET) -lm

test: all
	@for a in dane/A*; do \
		n=$${a#dane/A}; \
		echo "~~~~~~ test $$n ~~~~~~"; \
		$(TARGET) dane/A$$n dane/b$$n; \
	done

clean:
	rm -rf bin
