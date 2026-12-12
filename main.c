#include "main.h"


int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Erreur : utilisation : %s <MODE> <fichier.csv>\n", argv[0]);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1; /* Quitte avec un code d'erreur si le nombre d'arguments est incorrect */
    }

    /* Selection et lancement du mode demande par l'utilisateur */
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        return mode_year_data(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        return mode_age_data(argv[2]);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        return mode_crash_data(argv[2]);
    } else {
        /* Mode non reconnu : affiche l'aide puis quitte avec une erreur */
        printf("Erreur : mode '%s' inconnu.\n", argv[1]);
        printf("Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }
}

