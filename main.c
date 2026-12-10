#include "main.h"

int main(int argc, char *argv[]) {
    /* On attend exactement 3 arguments :
       - argv[0] : nom de l'executable
       - argv[1] : mode d'execution ("YEAR_DATA", "AGE_DATA" ou "CRASH_DATA")
       - argv[2] : chemin vers le fichier CSV d'entree */
    if (argc != 3) {
        printf("Erreur : utilisation : %s <MODE> <fichier.csv>\n", argv[0]);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1; /* Quitte avec un code d'erreur si le nombre d'arguments est incorrect */
    }

    /* Selection et lancement du mode demande par l'utilisateur */
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        return mode_year_data(argv[2]); /* Statistiques par annee */
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        return mode_age_data(argv[2]);  /* Repartition par age et histogramme */
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        return mode_crash_data(argv[2]); /* Recherche detaillee d'un accident (AVL) */
    } else {
        /* Mode non reconnu : affiche l'aide puis quitte avec une erreur */
        printf("Erreur : mode '%s' inconnu.\n", argv[1]);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }
}
