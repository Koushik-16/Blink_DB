CC = g++
CFLAGS = -std=c++17 -Wall -Wextra -O2

# Source files
SRCS = main.cpp server.cpp parser.cpp storage_engine.cpp skip_list.cpp bloom_filter.cpp
OBJS = $(SRCS:.cpp=.o)

# Executable name
TARGET = main

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lpthread

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
