#include "main.h"

#define TAILLE_TEXTE 64
#define AGE_MAX 120

/* Un chainon de la liste chainee represente UN age precis.
   Le petit tableau nb[genre][type] compte le nombre de personnes :
   - genre : 0 = inconnu, 1 = homme, 2 = femme
   - type  : 0 = inconnu, 1 = conducteur, 2 = passager, 3 = pieton */
typedef struct chainon_age {
    int age;
    int nb[3][4];
    struct chainon_age *suivant;
} ChainonAge;

/* Lit un entier au clavier et vide toujours le reste de la ligne */
int lire_entier() {
    int valeur = -1; // valeur neutre de sécurité comme dans year_data
    int lecture_ok = scanf("%d", &valeur);

    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }

    if (lecture_ok == EOF) {
        return 0;
    }
    if (lecture_ok != 1) {
        return -1;
    }
    return valeur;
}

/* Cree un nouveau chainon pour un age avec tous les compteurs a zero */
ChainonAge* creer_chainon_age(int age_personne) {
    ChainonAge* nouveau = malloc(sizeof(ChainonAge));
    if (nouveau == NULL) {
        printf("Erreur : impossible d'allouer la memoire.\n");
        exit(1);
    }

    nouveau->age = age_personne;
    int g, t;
    for (g = 0; g < 3; g++) {
        for (t = 0; t < 4; t++) {
            nouveau->nb[g][t] = 0; // on initialise
        }
    }
    nouveau->suivant = NULL;
    return nouveau;
}

/* Ajoute une personne dans la liste chainee (triee par age croissant).
   - Si l'age existe deja : on fait +1 dans la bonne case nb[genre][type].
   - Sinon : on cree un chainon et on l'insere a la bonne place. */
ChainonAge *ajouter_age(ChainonAge *tete, int age_personne, int genre, int type) {
    /* Cas 1 : liste vide OU le nouvel age est plus petit que le premier */
    if (tete == NULL || age_personne < tete->age) {
        ChainonAge *nouveau = creer_chainon_age(age_personne);
        nouveau->nb[genre][type]++;
        nouveau->suivant = tete;
        return nouveau;
    }

    /* Cas 2 : on avance tant que le chainon suivant a un age <= a l'age cherché */
    ChainonAge *courant = tete;
    while (courant->suivant != NULL && courant->suivant->age <= age_personne) {
        courant = courant->suivant;
    }

    /* Si on est deja sur le bon age, on augmente juste son compteur */
    if (courant->age == age_personne) {
        courant->nb[genre][type]++;
        return tete;
    }

    /* Sinon, on insere le nouveau chainon juste apres courant */
    ChainonAge *nouveau = creer_chainon_age(age_personne);
    nouveau->nb[genre][type]++;
    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;
    return tete;
}

/* Libere toute la memoire de la liste chainee avant de quitter */
void liberer_liste_age(ChainonAge *tete) {
    ChainonAge *courant = tete;
    while (courant != NULL) {
        ChainonAge *a_supprimer = courant;
        courant = courant->suivant;
        free(a_supprimer);
    }
}

/* 1. Lit le fichier CSV (trie OU melange) et remplit la liste chainee des ages */
ChainonAge *lire_fichier_age(char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        exit(1);
    }

    ChainonAge *tete = NULL;
    char ligne[TAILLE_LIGNE];
    int premiere_ligne = 1; //Indicateur : 1 = on est sur la 1re ligne (en-tete potentiel), 0 = lignes suivantes

    /* Variables pour stocker les 8 premieres colonnes d'une ligne */
    int annee;
    int id_accident;
    char id_vehicule[TAILLE_TEXTE]; // voir avec la prof si id_vehicule est un entier ou non idem pour id_accident
    int emplacement;
    int type_usager;
    int gravite;
    int genre;
    int annee_naissance;

    printf("Lecture du fichier en cours...\n");

    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        /* Si la premiere ligne est l'en-tete "year;...", on la saute */
        if (premiere_ligne == 1 && strncmp(ligne, "year;", 5) == 0) {
            premiere_ligne = 0;
        } else {
            premiere_ligne = 0;

            int nb_lus = sscanf(ligne, "%d;%d;%63[^;];%d;%d;%d;%d;%d",
                                &annee, &id_accident, id_vehicule, &emplacement,
                                &type_usager, &gravite, &genre, &annee_naissance);

            /* On traite la ligne si les 8 valeurs sont valides et l'annee de naissance valide */
            if (nb_lus == 8 && annee_naissance > 0 && annee_naissance <= annee) {
                int age_personne = annee - annee_naissance;
                /* On ignore les annees de naissance inconnues (0) ou aberrantes */
                if (age_personne >= 0 && age_personne <= AGE_MAX) {
                    /* Securite : si genre ou type est inconnu, on range dans la case 0 */
                    if (genre < 1 || genre > 2) {
                        genre = 0;
                    }
                    if (type_usager < 1 || type_usager > 3) {
                        type_usager = 0;
                    }

                    tete = ajouter_age(tete, age_personne, genre, type_usager); // Ajoute la personne a la liste triee et met a jour la tete si besoin
                }
            }
        }
    }

    fclose(fichier);
    printf("Lecture terminee !\n");
    return tete;
}

/* Compte le nombre de personnes d'un chainon qui correspondent aux 2 filtres :
   - filtre_genre : 0 = tous, 1 = hommes, 2 = femmes
   - filtre_type  : 0 = tous, 1 = conducteurs, 2 = passagers, 3 = pietons */
int compter_personnes(ChainonAge *c, int filtre_genre, int filtre_type) {
    int somme = 0;
    int g, t;

    for (g = 0; g < 3; g++) {
        for (t = 0; t < 4; t++) {
            int ok_genre;
            if (filtre_genre == 0 || g == filtre_genre) {
                ok_genre = 1;
            } else {
                ok_genre = 0;
            }

            int ok_type;
            if (filtre_type == 0 || t == filtre_type){
                ok_type = 1;
            } else {
                ok_type = 0;
                }

            if (ok_genre == 1 && ok_type == 1 ) {
                somme = somme + c->nb[g][t]; // si la condition est respecté on les ajoute dans la somme
            }
        }
    }

    return somme;
}

/* 2. Calcule le total puis affiche la pyramide des ages avec des etoiles '*' */
void afficher_pyramide_age(ChainonAge *tete, int filtre_genre, int filtre_type) {
    ChainonAge *courant = tete;
    int total = 0;

    /* Etape 1 : on calcule le nombre total de personnes concernees */
    while (courant != NULL) {
        total = total + compter_personnes(courant, filtre_genre, filtre_type);
        courant = courant->suivant;
    }

    printf("\n================ PYRAMIDE DES AGES ================\n");
    printf("Total concerne : %d personnes\n\n", total);

    if (total == 0) {
        printf("Aucune donnee ne correspond a ces filtres.\n");
        printf("===================================================\n");
        return; // arrete immédiatement l'execution de la fonction sans rien renvoyer
    }

    /* Etape 2 : on affiche chaque age avec son effectif, son % et ses etoiles */
    courant = tete;
    while (courant != NULL) {
        int val = compter_personnes(courant, filtre_genre, filtre_type);

        if (val > 0) {
            float pourcentage = (val * 100.0) / total;

            /* 10 etoiles pour 1% (limite max a 40 etoiles) pour que la pyramide soit lisible */
            float echelle = pourcentage * 10.0;
            int nb_etoiles = echelle;
            if (nb_etoiles > 40) {
                nb_etoiles = 40;
            }
            if (nb_etoiles == 0) {
                nb_etoiles = 1; /* Au moins 1 etoile si l'effectif n'est pas nul */
            }

            printf("Age %d (%d | %.2f%%) : ", courant->age, val, pourcentage); /* le %.2f sert à afficher 2 chiffres après la virgule
            pratique pour des pourcentages et le %% après le %2f est donc une convention de printf : « ce % n'annonce pas une variable, ca affiche simplement le caractère % à l'écran ».*/
            int i;
            for (i = 0; i < nb_etoiles; i++) {
                printf("*");
            }
            printf("\n");
        }

        courant = courant->suivant;
    }
    printf("===================================================\n");
}

/* 3. Menu interactif permettant de choisir les filtres ou de quitter avec 0 */
void menu_age(ChainonAge *tete) {
    int choix = -1; // valeur neutre de sécurité

    do {
        printf("\n--- Menu AGE_DATA ---\n");
        printf("1 : Afficher la pyramide des ages (avec ou sans filtres)\n");
        printf("0 : Quitter\n");
        printf("Choix : ");

        choix = lire_entier();

        if (choix == 1) {
            printf("\nFiltre GENRE (0 = tous, 1 = hommes, 2 = femmes) : ");
            int filtre_genre = lire_entier();

            printf("Filtre TYPE  (0 = tous, 1 = conducteurs, 2 = passagers, 3 = pietons) : ");
            int filtre_type = lire_entier();

            if (filtre_genre >= 0 && filtre_genre <= 2 && filtre_type >= 0 && filtre_type <= 3) {
                afficher_pyramide_age(tete, filtre_genre, filtre_type);
            } else {
                printf("Erreur : un des filtres est invalide.\n");
            }
        } else if (choix == 0) {
            printf("Fin du mode AGE_DATA.\n");
        } else {
            printf("Choix invalide, veuillez entrer 0 ou 1.\n");
        }

    } while (choix != 0);
}

/* 4. Point d'entree du mode AGE_DATA (appele depuis le main.c) */
int mode_age_data(char *nom_fichier) {
    ChainonAge *tete = lire_fichier_age(nom_fichier);
    if (tete == NULL) {
        return 1;
    }

    menu_age(tete);
    liberer_liste_age(tete);
    return 0;
}
