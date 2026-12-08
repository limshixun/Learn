CC = gcc
CFLAGS = -g -Wall -std=c99 -O0
LDFLAGS = -lm

SOURCES = main.c binary_tree.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = main.out

$(TARGET) : $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TARGET) : $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

.PHONY: clean

clean: 
	@rm -f $(TARGET) $(OBJECTS) core
