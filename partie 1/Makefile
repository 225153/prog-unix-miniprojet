CC     = gcc
CFLAGS = -Wall
SRCS   = clientudp serveurudp

all: $(SRCS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(SRCS) *.o

HOTE = localhost
PORT = 5000

# serveur seul (un terminal) : make run-serveur
run-serveur: serveurudp
	./serveurudp $(PORT)

# client seul (un autre terminal) : make run-client
run-client: clientudp
	./clientudp $(HOTE) $(PORT)

# serveur en arrière-plan, puis client, puis arrêt du serveur
run: all
	./serveurudp $(PORT) & \
	sleep 1; \
	./clientudp $(HOTE) $(PORT); \
	kill $$!

.PHONY: all clean run run-serveur run-client
