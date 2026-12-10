#include "main.h"

#define ANNEE_DEBUT 2005
#define ANNEE_FIN 2024
#define NB_ANNEES 20
#define NB_LISTES 2000


/* Stocke toutes les statistiques pour UNE seule annee */
typedef struct {
    int annee;          /* Annee exacte (de 2005 a 2024) */
    int nb_accidents;   /* Nombre d'accidents uniques */
    int indemnes;       /* gravite == 1 */
    int tues;           /* gravite == 2 */
    int blesses_graves; /* gravite == 3 */
    int blesses_legers; /* gravite == 4 */
} StatsAnnee;

/* Chainon de liste chainee (vu en cours) : stocke un numero d'accident deja vu */
typedef struct chainon {
    int elmt;
    struct chainon *suivant;
} Chainon;

/* Verifie si un numero d'accident est deja present dans la liste (1 = oui, 0 = non) */
int est_deja_vu(Chainon *tete, int id_accident) {
    Chainon *courant = tete;

    while (courant != NULL) {
        if (courant->elmt == id_accident) {
            return 1;
        }
        courant = courant->suivant;
    }

    return 0;
}

/* Ajoute un numero d'accident en debut de liste (insertDebut du cours) */
Chainon *ajouter_debut(Chainon *tete, int id_accident) {
    Chainon *nouveau = malloc(sizeof(Chainon));

    if (nouveau == NULL) {
        printf("Erreur : impossible d'allouer la memoire.\n");
        exit(1);
    }

    nouveau->elmt = id_accident;
    nouveau->suivant = tete;
    return nouveau;
}

/* Libere toute la memoire d'une liste chainee (evite les fuites memoire) */
void liberer_liste(Chainon *tete) {
    Chainon *courant = tete;
    while (courant != NULL) {
        Chainon *a_supprimer = courant;
        courant = courant->suivant;
        free(a_supprimer);
    }
}

/* 1. Initialise les 20 cases du tableau (2005 a 2024) avec tous les compteurs a zero */
void initialiser_tableau_annees(StatsAnnee tab[NB_ANNEES]) {
    int i;
    for (i = 0; i < NB_ANNEES; i++) {
        tab[i].annee = ANNEE_DEBUT + i;
        tab[i].nb_accidents = 0;
        tab[i].indemnes = 0;
        tab[i].tues = 0;
        tab[i].blesses_graves = 0;
        tab[i].blesses_legers = 0;
    }
}

/* 2. Affiche proprement le bilan complet d'une annee */
void afficher_stats_annee(StatsAnnee stats) {
    printf("\n========================================\n");
    printf("Statistiques pour l'annee %d\n", stats.annee);
    printf("========================================\n");
    printf("Nombre d'accidents : %d\n", stats.nb_accidents);
    printf("Indemnes (1)       : %d\n", stats.indemnes);
    printf("Tues (2)           : %d\n", stats.tues);
    printf("Blesses graves (3) : %d\n", stats.blesses_graves);
    printf("Blesses legers (4) : %d\n", stats.blesses_legers);
    printf("========================================\n");
}

/* 3. Lit le fichier CSV (trié OU melangé) et remplit le tableau des 20 annees.
      Retourne 0 si tout s'est bien passe, 1 en cas d'erreur d'ouverture. */
int lire_fichier_annees(char *nom_fichier, StatsAnnee tab[NB_ANNEES]) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        exit(1);
    }

    /* 20 annees x 2000 tiroirs (listes chainees vides) pour retenir les IDs deja vus */
    Chainon *ids_vus[NB_ANNEES][NB_LISTES];
    int i, j;
    for (i = 0; i < NB_ANNEES; i++) {
        for (j = 0; j < NB_LISTES; j++) {
            ids_vus[i][j] = NULL;
        }
    }

    char ligne[TAILLE_LIGNE]; // Buffer pour stocker temporairement une ligne lue du fichier CSV
    int premiere_ligne = 1; // Indicateur : 1 = on est sur la 1re ligne (en-tete potentiel), 0 = lignes suivantes

    /* Variables locales pour stocker les 6 premieres colonnes de chaque ligne */
    int annee;
    int id_accident;
    int id_vehicule;
    int emplacement;
    int type_usager;
    int gravite;

    printf("Lecture du fichier en cours...\n"); // sert si le fichier est lourd

    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        /* Si la toute premiere ligne est l'en-tete "year;...", on l'ignore */
        if (premiere_ligne == 1 && strncmp(ligne, "year;", 5) == 0) {
            premiere_ligne = 0;
        } else {
            premiere_ligne = 0;

            /* Extraction des 6 premieres colonnes separees par des ';' */
            int nb_lus = sscanf(ligne, "%d;%d;%d;%d;%d;%d",
                                &annee, &id_accident, &id_vehicule,
                                &emplacement, &type_usager, &gravite);

            /* On traite la ligne si les 6 valeurs sont valides et l'annee dans 2005..2024 */
            if (nb_lus == 6 && annee >= ANNEE_DEBUT && annee <= ANNEE_FIN) {
                int index = annee - ANNEE_DEBUT;

                /* On choisit le bon tiroir (de 0 a 1999) grace au modulo pour regarder rapidement si un accident a deja été compté */
                int num_liste = id_accident % NB_LISTES;
                if (num_liste < 0) {
                    num_liste = -num_liste;
                }

                /* Si cet id n'a jamais ete vu cette annee, on l'ajoute et on compte +1 accident */
                if (est_deja_vu(ids_vus[index][num_liste], id_accident) == 0) {
                    ids_vus[index][num_liste] = ajouter_debut(ids_vus[index][num_liste], id_accident);
                    tab[index].nb_accidents++;
                }

                /* Chaque ligne correspond a une victime : on compte sa gravite */
                if (gravite == 1) {
                    tab[index].indemnes++;
                } else if (gravite == 2) {
                    tab[index].tues++;
                } else if (gravite == 3) {
                    tab[index].blesses_graves++;
                } else if (gravite == 4) {
                    tab[index].blesses_legers++;
                }
            }
        }
    }

    fclose(fichier);

    /* Liberation de toutes les listes chainees temporaires (zero fuite memoire) */
    for (i = 0; i < NB_ANNEES; i++) {
        for (j = 0; j < NB_LISTES; j++) {
            liberer_liste(ids_vus[i][j]);
        }
    }

    printf("Lecture terminee !\n");
    return 0;
}

/* 4. Boucle interactive permettant de consulter les annees ou de quitter avec 0 */
void menu_annees(StatsAnnee tab[NB_ANNEES]) {
    int choix = -1; // valeur neutre de sécurité, choix c l'année choisi ou 0
    int lecture_ok;

    do {
        printf("\n--- Menu YEAR_DATA ---\n");
        printf("Entrez une annee entre %d et %d\n", ANNEE_DEBUT, ANNEE_FIN);
        printf("Entrez 0 pour quitter\n");
        printf("Choix : ");

        lecture_ok = scanf("%d", &choix);

        /* On vide le reste de la ligne du clavier dans tous les cas */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }

        if (lecture_ok == EOF) { // y a plus rien à lire, on est arrivé au bout donc on quitte le menu (choix =0)
            choix = 0;
        } else if (lecture_ok != 1) {
            printf("Saisie invalide, veuillez entrer un nombre entier.\n");
            choix = -1;
        } else if (choix == 0) {
            printf("Fin du mode YEAR_DATA.\n");
        } else if (choix >= ANNEE_DEBUT && choix <= ANNEE_FIN) {
            afficher_stats_annee(tab[choix - ANNEE_DEBUT]);
        } else {
            printf("Annee hors plage (%d - %d).\n", ANNEE_DEBUT, ANNEE_FIN);
        }

    } while (choix != 0);
}

/* 5. Point d'entree du mode YEAR_DATA (appele depuis le main.c) */
int mode_year_data(char *nom_fichier) {
    StatsAnnee tableau[NB_ANNEES];

    initialiser_tableau_annees(tableau);

    if (lire_fichier_annees(nom_fichier, tableau) != 0) {
        return 1;
    }

    menu_annees(tableau);
    return 0;
}
