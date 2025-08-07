#include "header.h"

int main() {
    srand(time(NULL));
    int choix;

    do {
        printf("\n====== MENU ======\n");
        printf("1. Ajouter un utilisateur\n");
        printf("2. Se connecter\n");
        printf("3. Afficher les utilisateurs\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);
        getchar(); // consommer le \n

        switch (choix) {
            case 1: ajouterUtilisateur(); break;
            case 2: menuConnexion(); break;
            case 3: afficherUtilisateurs2(FICHIER_BINAIRE); break;
            case 0:
                printf("Au revoir !\n");
                return 0;
                break;
            default: printf("Choix invalide\n");
        }
    } while (1);

    return 0;
}

