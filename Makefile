CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = bill_splitter
SRC     = bill_splitter.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean
