#include <gtk/gtk.h>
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

int sockfd = -1;
GtkWidget *e_serveur, *e_port, *e_user, *e_pass, *e_arg;
GtkWidget *combo, *texte, *b_connexion, *b_envoyer;

/* affiche un message dans la zone de résultat */
void afficher(const char *msg){
    gtk_text_buffer_set_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(texte)), msg, -1);
}

/* ferme la connexion et remet les boutons à l'état initial */
void deconnecter(void){
    close(sockfd);
    sockfd = -1;
    gtk_widget_set_sensitive(b_connexion, TRUE);
    gtk_widget_set_sensitive(b_envoyer, FALSE);
}

/* bouton Connexion : socket, connect, authentification, réception du menu */
void connexion(GtkWidget *w, gpointer data){
    struct sockaddr_in servaddr;
    struct hostent *hp;
    char buf[TAILLE], menu[TAILLE], *ligne;
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        afficher("Erreur socket");
        return;
    }

    hp = gethostbyname(gtk_entry_get_text(GTK_ENTRY(e_serveur)));
    if (hp == NULL) {
        afficher("Machine inconnue");
        close(sockfd);
        sockfd = -1;
        return;
    }
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(atoi(gtk_entry_get_text(GTK_ENTRY(e_port))));
    memcpy(&servaddr.sin_addr, hp->h_addr, hp->h_length);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        afficher("Connexion impossible");
        close(sockfd);
        sockfd = -1;
        return;
    }

    /* authentification : "nom motdepasse" */
    sprintf(buf, "%.49s %.49s", gtk_entry_get_text(GTK_ENTRY(e_user)),
            gtk_entry_get_text(GTK_ENTRY(e_pass)));
    write(sockfd, buf, strlen(buf) + 1);

    /* la réponse est la liste des services, ou ERREUR */
    n = read(sockfd, menu, TAILLE - 1);
    if (n <= 0) {
        afficher("Connexion perdue");
        close(sockfd);
        sockfd = -1;
        return;
    }
    menu[n] = 0;
    if (strcmp(menu, "ERREUR") == 0) {
        afficher("Authentification refusee");
        close(sockfd);
        sockfd = -1;
        return;
    }

    /* une ligne du menu = un choix de la liste déroulante */
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(combo));
    for (ligne = strtok(menu, "\n"); ligne != NULL; ligne = strtok(NULL, "\n"))
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combo), ligne);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combo), 0);

    gtk_widget_set_sensitive(b_connexion, FALSE);
    gtk_widget_set_sensitive(b_envoyer, TRUE);
    afficher("Connecte. Choisissez un service.");
}

/* bouton Envoyer : envoie "choix argument" et affiche le résultat */
void envoyer(GtkWidget *w, gpointer data){
    char buf[TAILLE], rep[TAILLE], *ligne;
    int choix, n;

    ligne = gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(combo));
    if (ligne == NULL)
        return;
    choix = atoi(ligne);
    g_free(ligne);

    sprintf(buf, "%d %.199s", choix, gtk_entry_get_text(GTK_ENTRY(e_arg)));
    write(sockfd, buf, strlen(buf) + 1);

    /* choix 0 : Fin */
    if (choix == 0) {
        deconnecter();
        afficher("Deconnecte.");
        return;
    }

    n = read(sockfd, rep, TAILLE - 1);
    if (n <= 0) {
        deconnecter();
        afficher("Connexion perdue");
        return;
    }
    rep[n] = 0;
    afficher(rep);
}

/* fermeture de la fenêtre : prévient le serveur si on est connecté */
void quitter(GtkWidget *w, gpointer data){
    if (sockfd != -1) {
        write(sockfd, "0", 2);
        close(sockfd);
    }
    gtk_main_quit();
}

int main(int argc, char *argv[]){
    GtkWidget *fenetre, *grille, *defil;

    gtk_init(&argc, &argv);

    fenetre = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(fenetre), "Client TCP");
    gtk_container_set_border_width(GTK_CONTAINER(fenetre), 10);
    g_signal_connect(fenetre, "destroy", G_CALLBACK(quitter), NULL);

    e_serveur = gtk_entry_new();
    e_port = gtk_entry_new();
    e_user = gtk_entry_new();
    e_pass = gtk_entry_new();
    e_arg = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(e_serveur), "localhost");
    gtk_entry_set_text(GTK_ENTRY(e_port), "5000");
    gtk_entry_set_visibility(GTK_ENTRY(e_pass), FALSE);
    gtk_widget_set_hexpand(e_serveur, TRUE);
    gtk_widget_set_hexpand(e_user, TRUE);

    combo = gtk_combo_box_text_new();

    b_connexion = gtk_button_new_with_label("Connexion");
    b_envoyer = gtk_button_new_with_label("Envoyer");
    gtk_widget_set_sensitive(b_envoyer, FALSE);
    g_signal_connect(b_connexion, "clicked", G_CALLBACK(connexion), NULL);
    g_signal_connect(b_envoyer, "clicked", G_CALLBACK(envoyer), NULL);

    texte = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(texte), FALSE);
    defil = gtk_scrolled_window_new(NULL, NULL);
    gtk_widget_set_size_request(defil, 500, 250);
    gtk_container_add(GTK_CONTAINER(defil), texte);

    grille = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grille), 6);
    gtk_grid_set_column_spacing(GTK_GRID(grille), 6);
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new("Serveur"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), e_serveur, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new("Port"), 2, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), e_port, 3, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new("Utilisateur"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), e_user, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new("Mot de passe"), 2, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), e_pass, 3, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), b_connexion, 0, 2, 4, 1);
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new("Service"), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), combo, 1, 3, 3, 1);
    gtk_grid_attach(GTK_GRID(grille), gtk_label_new("Nom (service 2 et 3)"), 0, 4, 1, 1);
    gtk_grid_attach(GTK_GRID(grille), e_arg, 1, 4, 3, 1);
    gtk_grid_attach(GTK_GRID(grille), b_envoyer, 0, 5, 4, 1);
    gtk_grid_attach(GTK_GRID(grille), defil, 0, 6, 4, 1);
    gtk_container_add(GTK_CONTAINER(fenetre), grille);

    gtk_widget_show_all(fenetre);
    gtk_main();
    return 0;
}
