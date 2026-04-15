# Variables
CC = gcc
CFLAGS = -Wall -Wextra -O2
LIBS = -lasound -lm
TARGET = track
SRC = track.c

# Default target
all: $(TARGET)

# Link the object files into the final executable
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

# Clean up the build
clean:
	rm -f $(TARGET)

# Run the program
run: all
	./$(TARGET)
