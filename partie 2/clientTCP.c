#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>

#define TAILLE 2048

int main(int argc, char *argv[]){
    struct sockaddr_in servaddr;
    struct hostent *hp;
    char buf[TAILLE], menu[TAILLE], rep[TAILLE], user[50], pass[50], arg[200];
    int sockfd, n, choix, c;

    if (argc != 3) {
        printf("Usage: %s <machine> <port>\n", argv[0]);
        exit(1);
    }

    /* 1. création du socket TCP */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    /* 2. adresse du serveur : nom -> IP (gethostbyname), port en ordre réseau */
    hp = gethostbyname(argv[1]);
    if (hp == NULL) {
        printf("machine inconnue\n");
        exit(1);
    }
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(atoi(argv[2]));
    memcpy(&servaddr.sin_addr, hp->h_addr, hp->h_length);

    /* 3. établissement de la connexion */
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        exit(1);
    }

    /* 4. authentification */
    printf("Nom d'utilisateur : ");
    scanf("%49s", user);
    printf("Mot de passe : ");
    scanf("%49s", pass);
    sprintf(buf, "%s %s", user, pass);
    write(sockfd, buf, strlen(buf) + 1);

    /* la réponse est la liste des services, ou ERREUR */
    n = read(sockfd, menu, TAILLE - 1);
    if (n <= 0) {
        printf("Connexion perdue\n");
        exit(1);
    }
    menu[n] = 0;
    if (strcmp(menu, "ERREUR") == 0) {
        printf("Authentification refusee\n");
        close(sockfd);
        exit(1);
    }

    /* 5. répéter : menu, choix, demande, résultat, jusqu'à Fin (0) */
    do {
        printf("\n%s", menu);
        printf("Choix : ");
        n = scanf("%d", &choix);
        if (n == EOF)
            break;
        if (n == 0) {
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            choix = -1;
        }

        if (choix < 0 || choix > 4) {
            printf("Choix invalide : entrez un nombre entre 0 et 4\n");
            continue;
        }

        arg[0] = 0;
        if (choix == 2 || choix == 3) {
            printf("Nom : ");
            scanf(" %199[^\n]", arg);
        }
        sprintf(buf, "%d %s", choix, arg);
        write(sockfd, buf, strlen(buf) + 1);

        if (choix != 0) {
            n = read(sockfd, rep, TAILLE - 1);
            if (n <= 0) {
                printf("Connexion perdue\n");
                break;
            }
            rep[n] = 0;
            printf("Resultat :\n%s\n", rep);
        }
    } while (choix != 0);

    /* 6. fermeture */
    close(sockfd);
    return 0;
}
