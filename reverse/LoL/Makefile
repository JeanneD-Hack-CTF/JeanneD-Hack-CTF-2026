CC=gcc
TARGET=lol

all:
	$(CC) $(TARGET).c -o $(TARGET)
	strip --keep-symbol=main $(TARGET)

clean:
	rm -f $(TARGET)
