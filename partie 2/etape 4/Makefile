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

PORT = 5000

# serveur seul (un terminal) : make run-serveur
run-serveur: serveurTCP
	./serveurTCP $(PORT)

# client graphique seul (un autre terminal) : make run-client
run-client: clientTCP
	./clientTCP

# serveur en arrière-plan, puis client graphique, puis arrêt du serveur
run: all
	./serveurTCP $(PORT) & \
	sleep 1; \
	./clientTCP; \
	kill $$!

.PHONY: all clean run run-serveur run-client
