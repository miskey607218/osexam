CC = cc
OBJS = main.o cmd.o parse.o
TARGET = sh

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

main.o: main.c cmd.h parse.h
	$(CC) -c main.c

cmd.o: cmd.c cmd.h
	$(CC) -c cmd.c

parse.o: parse.c parse.h cmd.h
	$(CC) -c parse.c

clean:
	rm -f $(OBJS) $(TARGET)
