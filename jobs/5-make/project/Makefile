CC = cc
CFLAGS = -c
OBJS = main.o min.o max.o
TARGET = app

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

main.o: main.c min.h max.h
	$(CC) $(CFLAGS) main.c

min.o: min.c min.h
	$(CC) $(CFLAGS) min.c

max.o: max.c max.h
	$(CC) $(CFLAGS) max.c

clean:
	rm -f $(OBJS) $(TARGET)