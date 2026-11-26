CC     = gcc
CFLAGS = -Wall
SRCS   = clientudp serveurudp

all: $(SRCS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(SRCS) *.o

.PHONY: all clean
