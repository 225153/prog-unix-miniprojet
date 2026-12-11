CC     = gcc
CFLAGS = -Wall
SRCS   = clientTCP serveurTCP

all: $(SRCS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(SRCS) *.o

.PHONY: all clean
