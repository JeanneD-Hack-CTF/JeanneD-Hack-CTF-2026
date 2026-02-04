TARGET=retro_level
CC=gcc
CFLAGS=-g -fno-stack-protector -z execstack -no-pie -O0
LDFLAGS=

all:
	$(CC) $(CFLAGS) $(TARGET).c $(LDFLAGS) -o $(TARGET) 

clean:
	rm -rf $(TARGET)
