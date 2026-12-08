CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -O2
SRCS    = main.c notice.c
TARGET  = notice-studio

ifeq ($(OS),Windows_NT)
BIN = $(TARGET).exe
RM  = del /Q
else
BIN = $(TARGET)
RM  = rm -f
endif

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRCS) notice.h
	$(CC) $(CFLAGS) $(SRCS) -o $(BIN)

run: $(BIN)
	./$(BIN)

clean:
	-$(RM) $(BIN)
