# Makefile for bw_threshold.c

CC = gcc
CFLAGS = -Wall -O2
TARGET = pseudoscheduler
SRC = pseudoscheduler.c

all: $(TARGET)

$(TARGET):
	$(CC) $(CFLAGS) -g -lpthread -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
