# Makefile for Token Ring Simulation using Semaphores
# Author: Kenny Adenuga

CC = gcc
CFLAGS = -Wall -std=gnu99
TARGET = tokenring
SRC = semaphore.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)
