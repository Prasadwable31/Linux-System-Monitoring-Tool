CC = gcc

TARGET = Myexe

# Source files
SRCS = main.c cpu.c memory.c process.c

# Object files
OBJS = $(SRCS:.c=.o)

# Link object files
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)
	
all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

# Compile .c to .o
%.o: %.c
	$(CC) -c $< -w

clean:
	rm -f *.o $(TARGET)