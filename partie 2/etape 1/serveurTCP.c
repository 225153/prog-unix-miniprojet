#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <dirent.h>
#include <fcntl.h>

#define TAILLE 2048
#define USER "admin"
#define PASS "1234"

#define MENU "1. Date et heure du serveur\n" \
             "2. Liste des fichiers d'un repertoire\n" \
             "3. Contenu d'un fichier\n" \
             "4. Duree de la connexion\n" \
             "0. Fin\n"

/* Dialogue avec un client (exécuté par le processus fils) */
void traiter_client(int fd){
    char buf[TAILLE], rep[TAILLE], user[50], pass[50], arg[200];
    int choix, n, f;
    time_t debut = time(NULL);
    time_t maintenant;
    struct tm *t;
    DIR *d;
    struct dirent *e;

    /* authentification : le client envoie "nom motdepasse" */
    n = read(fd, buf, TAILLE - 1);
    if (n <= 0)
        return;
    buf[n] = 0;
    user[0] = pass[0] = 0;
    sscanf(buf, "%49s %49s", user, pass);
    if (strcmp(user, USER) != 0 || strcmp(pass, PASS) != 0) {
        write(fd, "ERREUR", 7);
        return;
    }
    /* en cas de succès, la réponse est la liste des services */
    write(fd, MENU, strlen(MENU) + 1);

    /* boucle : une demande "choix argument" -> un résultat */
    while (1) {
        n = read(fd, buf, TAILLE - 1);
        if (n <= 0)
            break;
        buf[n] = 0;
        choix = -1;
        arg[0] = 0;
        sscanf(buf, "%d %199[^\n]", &choix, arg);
        if (choix == 0)
            break;

        rep[0] = 0;
        if (choix == 1) {
            maintenant = time(NULL);
            t = localtime(&maintenant);
            sprintf(rep, "%02d/%02d/%04d %02d:%02d:%02d", t->tm_mday, t->tm_mon + 1,
                    t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec);
        } else if (choix == 2) {
            d = opendir(arg);
            if (d == NULL)
                strcpy(rep, "Repertoire introuvable");
            else {
                while ((e = readdir(d)) != NULL && strlen(rep) + strlen(e->d_name) + 2 < TAILLE) {
                    strcat(rep, e->d_name);
                    strcat(rep, "\n");
                }
                closedir(d);
            }
        } else if (choix == 3) {
            f = open(arg, O_RDONLY);
            if (f == -1)
                strcpy(rep, "Fichier introuvable");
            else {
                n = read(f, rep, TAILLE - 1);
                if (n < 0)
                    n = 0;
                rep[n] = 0;
                close(f);
            }
        } else if (choix == 4) {
            sprintf(rep, "Duree de connexion : %ld secondes", (long)(time(NULL) - debut));
        } else {
            strcpy(rep, "Choix invalide");
        }
        write(fd, rep, strlen(rep) + 1);
    }
}

int main(int argc, char *argv[]){
    struct sockaddr_in servaddr, cliaddr;
    socklen_t len;
    int sockfd, fd2;

    if (argc != 2) {
        printf("Usage: %s <port>\n", argv[0]);
        exit(1);
    }

    /* 1. création du socket TCP */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    /* 2. adresse locale : toutes les interfaces, port en ordre réseau */
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(atoi(argv[1]));

    /* 3. bind puis listen */
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }
    listen(sockfd, 5);

    /* les fils terminés ne restent pas zombies */
    signal(SIGCHLD, SIG_IGN);

    /* 4. serveur parallèle : un fils par client */
    while (1) {
        len = sizeof(cliaddr);
        fd2 = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
        if (fd2 == -1)
            continue;
        printf("Client connecte : %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        if (fork() == 0) {
            close(sockfd);
            traiter_client(fd2);
            close(fd2);
            exit(0);
        }
        close(fd2);
    }
    return 0;
}
