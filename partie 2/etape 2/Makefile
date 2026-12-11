CC     = gcc
CFLAGS = -Wall
SRCS   = clientTCP serveurTCP

all: $(SRCS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(SRCS) *.o

HOTE = localhost
PORT = 5000

# serveur seul (un terminal) : make run-serveur
run-serveur: serveurTCP
	./serveurTCP $(PORT)

# client seul (un autre terminal) : make run-client
run-client: clientTCP
	./clientTCP $(HOTE) $(PORT)

# serveur en arrière-plan, puis client, puis arrêt du serveur
run: all
	./serveurTCP $(PORT) & \
	sleep 1; \
	./clientTCP $(HOTE) $(PORT); \
	kill $$!

.PHONY: all clean run run-serveur run-client
