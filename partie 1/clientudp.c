#include <sys/types.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <netdb.h>
#include <time.h>

#define NMAX 150

int main(int argc, char *argv[]){
    struct sockaddr_in servaddr;
    struct hostent *hp;
    int nb, rep[NMAX], n, i;

    if (argc != 3) {
        printf("Usage: %s <machine> <port>\n", argv[0]);
        exit(1);
    }

    /* 1. création du socket UDP */
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    /* 2. adresse distante : nom -> IP (gethostbyname), port en ordre réseau (htons) */
    hp = gethostbyname(argv[1]);
    if (hp == NULL) {
        printf("machine inconnue\n");
        exit(1);
    }
    
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(atoi(argv[2]));
    memcpy(&servaddr.sin_addr, hp->h_addr, hp->h_length);

    /* 3. tirage d'un nombre aléatoire dans [1, NMAX] et envoi */
    srand(time(NULL));
    nb = rand() % NMAX + 1;
    printf("Nombre envoye : %d\n", nb);
    sendto(sockfd, &nb, sizeof(nb), 0, (struct sockaddr *)&servaddr, sizeof(servaddr));

    /* 4. réception de la réponse */
    n = recvfrom(sockfd, rep, sizeof(rep), 0, NULL, NULL);
    for (i = 0; i < n / (int)sizeof(int); i++)
        printf("Reponse %d : %d\n", i + 1, rep[i]);

    /* 5. fermeture */
    close(sockfd);
    return 0;
}