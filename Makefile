CC = gcc

CFLAGS = -Wall -pthread -Iinclude

SRC = src/main.c src/queue.c src/cpu.c src/metrics.c					
				
	TARGET = minikernel

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run:
	./$(TARGET)

clean:
	rm -f $(TARGET)