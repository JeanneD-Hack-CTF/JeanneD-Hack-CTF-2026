CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -O2 -fPIE -fstack-protector-strong #-DDEBUG 

TARGET = pwncraft_server 
SRC = main.c sha1.c ws.c frame.c client.c
OBJ = main.o sha1.o ws.o frame.o client.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)
	strip $(TARGET)

%.o: %.c 
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
