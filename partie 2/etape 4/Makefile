CC       = gcc
CFLAGS   = -Wall
GTKFLAGS = $(shell pkg-config --cflags gtk+-3.0)
GTKLIBS  = $(shell pkg-config --libs gtk+-3.0)

all: clientTCP serveurTCP

# client graphique (GTK 3)
clientTCP: clientTCP.c
	$(CC) $(CFLAGS) $< -o $@ $(GTKFLAGS) $(GTKLIBS)

serveurTCP: serveurTCP.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f clientTCP serveurTCP *.o

.PHONY: all clean
