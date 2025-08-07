#include "header.h"

char *genererMotDePasse() {
    static char motDePasse[13]; // 8 caractères + \0
    char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789@#!:;.?,$*%^&";
    int len = strlen(charset);

    for (int i = 0; i < 12; i++) {
        motDePasse[i] = charset[rand() % len];
    }
    motDePasse[12] = '\0';
    return motDePasse;
}

void enregistrerDansBinaire(Utilisateur user, const char *filename) {
    FILE *f = fopen(filename, "ab");
    if (f == NULL) {
        perror("Erreur fichier binaire");
        return;
    }
    fwrite(&user, sizeof(Utilisateur), 1, f);
    fclose(f);
}

void enregistrerDansTexte(Utilisateur user, const char *filename) {
    FILE *f = fopen(filename, "a");
    if (f == NULL) {
        perror("Erreur fichier texte");
        return;
    }
    fprintf(f, "%s,%s,%s,********\n", user.nom, user.prenom, user.email);
    fclose(f);
}

void afficherUtilisateurs1(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        perror("Erreur fichier binaire");
        return;
    }

    Utilisateur user;
    printf("\n=== Liste des utilisateurs ===\n");
    while (fread(&user, sizeof(Utilisateur), 1, f)) {
        printf("Nom : %s\nPrénom : %s\nEmail : %s\nMot de passe : ********\n--------------------------\n",
               user.nom, user.prenom, user.email);
    }
    fclose(f);
}

void afficherUtilisateurs2(const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (f == NULL) {
        perror("Erreur ouverture fichier binaire");
        return;
    }

    Utilisateur user;

    printf("\n%-20s %-20s %-30s %-15s\n", "Nom", "Prénom", "Email", "Mot de passe");
    printf("--------------------------------------------------------------------------------------\n");

    while (fread(&user, sizeof(Utilisateur), 1, f)) {
        printf("%-20s %-20s %-30s %-15s\n",
               user.nom,
               user.prenom,
               user.email,
               "********");
    }

    fclose(f);
}

int verifierConnexion(const char *email, const char *motDePasse, const char *filename, Utilisateur *resultUser) {
    FILE *f = fopen(filename, "rb+");
    if (f == NULL) {
        perror("Erreur ouverture fichier binaire");
        return 0;
    }

    Utilisateur user;
    long pos;
    while ((pos = ftell(f)), fread(&user, sizeof(Utilisateur), 1, f)) {
        if (strcmp(user.email, email) == 0 && strcmp(user.motDePasse, motDePasse) == 0) {
            // Authentifié
            if (resultUser != NULL) {
                *resultUser = user;
            }
            fclose(f);
            return 1;
        }
    }

    fclose(f);
    return 0;
}

void modifierMotDePasse(Utilisateur *user) {
    char nouveau[MAX_LEN];
    printf("Vous devez changer votre mot de passe : ");
    fgets(nouveau, MAX_LEN, stdin);
    nouveau[strcspn(nouveau, "\n")] = 0;

    strcpy(user->motDePasse, nouveau);
    user->premierLogin = 0;

    // Mettre à jour dans le fichier
    FILE *f = fopen(FICHIER_BINAIRE, "rb+");
    if (!f) return;
    Utilisateur temp;
    long pos;
    while ((pos = ftell(f)), fread(&temp, sizeof(Utilisateur), 1, f) == 1) {
        if (strcmp(temp.email, user->email) == 0) {
            fseek(f, pos, SEEK_SET);
            fwrite(user, sizeof(Utilisateur), 1, f);
            break;
        }
    }
    fclose(f);
    printf("Mot de passe mis a jour.\n");
}

int emailValide(const char *email) {
    int len = strlen(email);
    if (len < 5) return 0; // trop court pour être valide

    // L'email ne doit pas commencer ni finir par '@' ou '.'
    if (email[0] == '@' || email[0] == '.' || email[len - 1] == '@' || email[len - 1] == '.') {
        return 0;
    }

    int arobaseTrouvee = 0;
    int pointApresArobase = 0;

    for (int i = 0; i < len; i++) {
        if (isspace(email[i])) return 0; // pas d'espaces

        if (email[i] == '@') {
            if (arobaseTrouvee) return 0; // plus d’un @
            arobaseTrouvee = 1;
        } else if (email[i] == '.' && arobaseTrouvee) {
            pointApresArobase = 1;
        }
    }

    return (arobaseTrouvee && pointApresArobase);
}

int emailExiste(const char *email, const char *filename) {
    FILE *f = fopen(filename, "rb");
    if (!f) return 0;

    Utilisateur user;
    while (fread(&user, sizeof(Utilisateur), 1, f)) {
        if (strcmp(user.email, email) == 0) {
            fclose(f);
            return 1; // email déjà utilisé
        }
    }

    fclose(f);
    return 0; // email unique
}

void ajouterUtilisateur() {
    Utilisateur user;
    char *pwd = genererMotDePasse();
    user.premierLogin = 1;
    strcpy(user.motDePasse, pwd);

    printf("Nom : ");
    fgets(user.nom, MAX_LEN, stdin);
    user.nom[strcspn(user.nom, "\n")] = 0;

    printf("Prénom : ");
    fgets(user.prenom, MAX_LEN, stdin);
    user.prenom[strcspn(user.prenom, "\n")] = 0;

    do {
        printf("Email : ");
        fgets(user.email, MAX_LEN, stdin);
        user.email[strcspn(user.email, "\n")] = 0;
        if (!emailValide(user.email)) {
            printf("Email invalide.\n");
            printf("L'email doit contenir exactement  : \n - un '@',\n - un '.' apres le '@',\n - ne pas commencer ou finir par '@' ou '.' et \n - ne pas contenir d'espaces.\n");
            continue;
        }
        if (emailExiste(user.email, FICHIER_BINAIRE)) {
            printf("Cet email est deja utilise. Veuillez en choisir un autre.\n");
            continue;
        }

        break; // email valide et unique

    } while (1);

    enregistrerDansBinaire(user, FICHIER_BINAIRE);
    enregistrerDansTexte(user, FICHIER_TEXTE);

    printf("Utilisateur enregistre.\n");
    printf("Mot de passe initial : %s (a changer a la premiere connexion)\n", pwd);
}

void menuConnexion() {
    char email[MAX_LEN];
    char motDePasse[MAX_LEN];
    Utilisateur user;

    printf("Email : ");
    fgets(email, MAX_LEN, stdin);
    email[strcspn(email, "\n")] = 0;

    printf("Mot de passe : ");
    fgets(motDePasse, MAX_LEN, stdin);
    motDePasse[strcspn(motDePasse, "\n")] = 0;

    if (verifierConnexion(email, motDePasse, FICHIER_BINAIRE, &user)) {
        printf("Connexion reussie !\n");
        if (user.premierLogin) {
            modifierMotDePasse(&user);
        } else {
            printf("Bienvenue %s %s !\n", user.prenom, user.nom);
        }
    } else {
        printf("Email ou mot de passe incorrect.\n");
    }
}
