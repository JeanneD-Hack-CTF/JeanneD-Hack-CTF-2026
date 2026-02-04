CC=gcc
CFLAGS=-fPIC -Wall -O2
LDFLAGS=-shared
TARGET=libpasscode.so
SRC=passcode.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $^
	strip $@

clean:
	rm -f $(TARGET) 
