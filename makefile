CC = g++
CFLAGS = -Wall -Wextra -std=c++17

all: Lab9

Lab9: Lab9.cpp
	$(CC) $(CFLAGS) Lab9.cpp -o Lab9

clean:
	rm -f Lab9
