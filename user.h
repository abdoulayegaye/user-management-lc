#define MAX_LEN 100

typedef struct {
    char nom[MAX_LEN];
    char prenom[MAX_LEN];
    char email[MAX_LEN];
    char motDePasse[MAX_LEN];
    int premierLogin; // 1 = doit changer mot de passe
} Utilisateur;

char *genererMotDePasse();
void enregistrerDansBinaire(Utilisateur user, const char *filename);
void enregistrerDansTexte(Utilisateur user, const char *filename);
void afficherUtilisateurs1(const char *filename) ;
void afficherUtilisateurs2(const char *filename) ;
int verifierConnexion(const char *email, const char *motDePasse, const char *filename, Utilisateur *resultUser);
void modifierMotDePasse(Utilisateur *user);
int emailValide(const char *email);
int emailExiste(const char *email, const char *filename);
void ajouterUtilisateur();
void menuConnexion();
