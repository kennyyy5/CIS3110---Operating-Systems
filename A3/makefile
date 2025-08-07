# Makefile for Token Ring Simulation using Semaphores
# Author: Kenny Adenuga

CC = gcc
CFLAGS = -Wall -std=gnu99
TARGET = tokensim
SRC = semaphore.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) -lpthread

clean:
	rm -f $(TARGET)
