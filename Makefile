OBJECTS = main.o freq.o hand.o
CC = gcc
CFLAGS = -Werror -g
EXECUTABLE = qwerty

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm $(EXECUTABLE) $(wildcard *.o)
