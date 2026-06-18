CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
TARGET = tests

SRC = tests.c \
      CNF_conversion.c \
      validCNF.c \
      readCNFfile.c \
      writeToFile.c \
      truthTable.c \
      infix.c \
      infixToPrefix.c \
      prefixToTree.c

OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Cross-platform clean
clean:
ifeq ($(OS),Windows_NT)
	del /F /Q *.o $(TARGET).exe
else
	rm -f *.o $(TARGET)
endif
