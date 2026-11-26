#include <sys/types.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define NMAX 150

int main(int argc, char *argv[]){
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;
    int nb, rep[NMAX], n, i;

    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    /* 1. création du socket UDP */
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    /* 2. adresse locale : toutes les interfaces (INADDR_ANY), port en ordre réseau */
    
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(atoi(argv[1]));

    /* 3. nommage du socket */
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    /* 4. boucle : réception de n, envoi de n nombres tirés au sort */
    srand(time(NULL));
    while (1) {
        len = sizeof(cliaddr);
        n = recvfrom(sockfd, &nb, sizeof(nb), 0, (struct sockaddr *)&cliaddr, &len);
        if (n <= 0 || nb < 1 || nb > NMAX)
            continue;
        printf("Recu %d de %s:%d\n", nb, inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        for (i = 0; i < nb; i++)
            rep[i] = rand();
        sendto(sockfd, rep, nb * sizeof(int), 0, (struct sockaddr *)&cliaddr, len);
    }

    close(sockfd);
    return 0;
}
