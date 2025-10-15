CC = gcc
CFLAGS=-c -Wall
LDFLAGS= 
SOURCES = main.c parser.c
OBJECTS=$(SOURCES:.c=.o)
EXECUTABLE=vectlab.out

# Seems this is the topmost build; neat
all: $(SOURCES) $(EXECUTABLE)

-include $(OBJECTS:.o=.d)

$(EXECUTABLE): $(OBJECTS)
	$(CC) $(OBJECTS) $(LDFLAGS) -o $@

.c.o:
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(EXECUTABLE) *.d