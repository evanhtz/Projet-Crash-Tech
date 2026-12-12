#include "main.h"
#define TAILLE_TEXTE 64

/* Liste chainee des victimes d'un vehicule (1 chainon = 1 personne) */
typedef struct chainon_victime {
    int type_usager;
    int genre;
    int age;
    int gravite;
    struct chainon_victime *suivant;
} ChainonVictime;

/* Liste chainee des vehicules d'un accident (1 chainon = 1 vehicule) */
typedef struct chainon_vehicule {
    char id_vehicule[TAILLE_TEXTE];
    int trajet;
    ChainonVictime *victimes;         /* tete de la liste des victimes de ce vehicule */
    struct chainon_vehicule *suivant;
} ChainonVehicule;

/* Noeud de l'AVL = 1 accident unique */
typedef struct noeud_avl {
    long long cle;                    // cle numerique unique
    int annee;                        // annee de l'accident
    char id_accident[TAILLE_TEXTE];   // collision_id (garde les zeros devant, ex: "00000001")
    int equilibre;
    ChainonVehicule *vehicules;       // tete de la liste chainee des vehicules de cet accident
    struct noeud_avl *fg;
    struct noeud_avl *fd;
} NoeudAVL;

/* Construit une cle numerique unique (ex: 2005 et "00000001" -> 2005000000001) */
long long construire_cle(int annee, char *id_accident) { /* la cle est grande : un int ou un long simple ne suffit pas */
    long long id_num = atoll(id_accident); /* convertit la chaine id_accident en grand entier */
    long long annee_ll = annee;            /* passe l'annee en long long pour eviter un overflow lors de la multiplication */
    long long decalage = 1000000000;       /* decale l'annee de 9 chiffres pour laisser de la place a id_num */
    return annee_ll * decalage + id_num;
}


   // PARTIE 1 : LISTES CHAINEES (VICTIMES ET VEHICULES)


/* Ajoute une victime au debut de la liste des victimes d'un vehicule */
ChainonVictime *ajouter_victime(ChainonVictime *tete, int type, int genre, int age, int gravite) {
    ChainonVictime *nouveau = malloc(sizeof(ChainonVictime));
    if (nouveau == NULL) {
        printf("Erreur : impossible d'allouer la memoire.\n");
        exit(1);
    }

    /* Remplissage des informations de la victime */
    nouveau->type_usager = type;
    nouveau->genre = genre;
    nouveau->age = age;
    nouveau->gravite = gravite;


    nouveau->suivant = tete;
    return nouveau;
}

/* Cherche un vehicule dans l'accident, ou le cree au debut s'il n'existe pas encore */
ChainonVehicule *trouver_ou_creer_vehicule(NoeudAVL *accident, char *id_vehicule, int trajet) {
    ChainonVehicule *temp = accident->vehicules;

    /* Parcours de la liste des vehicules de cet accident */
    while (temp != NULL) {
        /* strcmp renvoie 0 si les deux chaines sont identiques */
        if (strcmp(temp->id_vehicule, id_vehicule) == 0) {
            return temp; /* vehicule deja present : on le renvoie directement */
        }
        temp = temp->suivant;
    }

    /* Le vehicule n'a pas ete trouve : on en alloue un nouveau */
    ChainonVehicule *nouveau = malloc(sizeof(ChainonVehicule));
    if (nouveau == NULL) {
        printf("Erreur : impossible d'allouer la memoire.\n");
        exit(1);
    }


    strcpy(nouveau->id_vehicule, id_vehicule); // Copie l'identifiant recu dans le nouveau chainon
    nouveau->trajet = trajet;
    nouveau->victimes = NULL;             /* aucune victime rattachee pour l'instant */
    nouveau->suivant = accident->vehicules; /* insertion en tete de liste */
    accident->vehicules = nouveau;
    return nouveau;
}

/* Libere toutes les victimes puis tous les vehicules d'un accident */
void liberer_vehicules(ChainonVehicule *tete_veh) {
    while (tete_veh != NULL) {
        /* D'abord vider la liste des victimes de ce vehicule */
        ChainonVictime *vic = tete_veh->victimes;
        while (vic != NULL) {
            ChainonVictime *supp_vic = vic; /* sauvegarde le chainon avant d'avancer */
            vic = vic->suivant;
            free(supp_vic);
        }

        /* Puis liberer le chainon du vehicule lui-meme */
        ChainonVehicule *supp_veh = tete_veh;
        tete_veh = tete_veh->suivant;
        free(supp_veh);
    }
}


   // PARTIE 2 : AVL DES ACCIDENTS (EQUILIBRAGE PAR FACTEUR D'EQUILIBRE)



int max_val(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}


int min_val(int a, int b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}

int min3_val(int a, int b, int c) {
    int m = a;
    if (b < m) m = b;
    if (c < m) m = c;
    return m;
}


int max3_val(int a, int b, int c) {
    int m = a;
    if (b > m) m = b;
    if (c > m) m = c;
    return m;
}

NoeudAVL *rotationGauche(NoeudAVL *a) {
    NoeudAVL *pivot;
    int eq_a, eq_p;

    /* Le fils droit devient la nouvelle racine locale (pivot) */
    pivot = a->fd;
    a->fd = pivot->fg; /* le sous-arbre gauche du pivot passe a droite de a */
    pivot->fg = a;     /* a descend a gauche du pivot */

    /* Sauvegarde des anciens facteurs d'equilibre avant mise a jour */
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    /* Recalcul des nouveaux facteurs d'equilibre  */
    a->equilibre = eq_a - max_val(eq_p, 0) - 1;
    pivot->equilibre = min3_val(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);

    a = pivot;
    return a;
}


NoeudAVL *rotationDroite(NoeudAVL *a) {
    NoeudAVL *pivot;
    int eq_a, eq_p;

    /* Le fils gauche devient la nouvelle racine locale (pivot) */
    pivot = a->fg;
    a->fg = pivot->fd; /* le sous-arbre droit du pivot passe a gauche de a */
    pivot->fd = a;     /* a descend a droite du pivot */

    /* Sauvegarde des anciens facteurs d'equilibre avant mise a jour */
    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    /* Recalcul des nouveaux facteurs d'equilibre */
    a->equilibre = eq_a - min_val(eq_p, 0) + 1;
    pivot->equilibre = max3_val(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    a = pivot;
    return a;
}


NoeudAVL *doubleRotationGauche(NoeudAVL *a) {
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}


NoeudAVL *doubleRotationDroite(NoeudAVL *a) {
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

/* Reequilibre un noeud AVL si son facteur d'equilibre atteint +2 ou -2 */
NoeudAVL *equilibrerAVL(NoeudAVL *a) {
    /* Trop lourd a droite (equilibre >= 2) */
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);       /* desequilibre droite-droite -> rotation simple */
        } else {
            return doubleRotationGauche(a); /* desequilibre droite-gauche -> rotation double */
        }
    }
    /* Trop lourd a gauche (equilibre <= -2) */
    else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);       /* desequilibre gauche-gauche -> rotation simple */
        } else {
            return doubleRotationDroite(a); /* desequilibre gauche-droite -> rotation double */
        }
    }

    /* Deja equilibre (equilibre entre -1 et 1) */
    return a;
}

/* Alloue et initialise un nouveau noeud d'accident dans l'AVL */
NoeudAVL *creer_noeud_avl(long long cle, int annee, char *id_accident) {
    NoeudAVL *nouveau = malloc(sizeof(NoeudAVL));
    if (nouveau == NULL) {
        printf("Erreur : impossible d'allouer la memoire.\n");
        exit(1);
    }

    nouveau->cle = cle;
    nouveau->annee = annee;
    strcpy(nouveau->id_accident, id_accident);
    nouveau->equilibre = 0; /* le noeud n'a pas encore de fils a sa creation */
    nouveau->vehicules = NULL;
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    return nouveau;
}

/* Insere un accident dans l'AVL (ou ajoute la victime s'il existe deja) avec suivi de *h */
NoeudAVL *inserer_avl(NoeudAVL *racine, long long cle, int annee, char *id_accident,
                      char *id_vehicule, int trajet, int type, int genre,
                      int age, int gravite, int *h) {
    /* Cas 1 : emplacement trouve -> creation d'un nouvel accident */
    if (racine == NULL) {
        *h = 1; /* la hauteur de ce sous-arbre augmente de 1 */
        NoeudAVL *nouveau = creer_noeud_avl(cle, annee, id_accident);
        ChainonVehicule *veh = trouver_ou_creer_vehicule(nouveau, id_vehicule, trajet);
        veh->victimes = ajouter_victime(veh->victimes, type, genre, age, gravite);
        return nouveau;
    }

    /* Cas 2 : descente a gauche ou a droite selon la cle */
    if (cle < racine->cle) {
        racine->fg = inserer_avl(racine->fg, cle, annee, id_accident,
                                 id_vehicule, trajet, type, genre, age, gravite, h);
        *h = -(*h); /* insertion a gauche : fait diminuer l'equilibre (hauteur(fd) - hauteur(fg)) */
    } else if (cle > racine->cle) {
        racine->fd = inserer_avl(racine->fd, cle, annee, id_accident,
                                 id_vehicule, trajet, type, genre, age, gravite, h);
    } else {
        /* Cas 3 : l'accident existe deja (meme cle) -> on ajoute le vehicule / la victime */
        ChainonVehicule *veh = trouver_ou_creer_vehicule(racine, id_vehicule, trajet);
        veh->victimes = ajouter_victime(veh->victimes, type, genre, age, gravite);
        *h = 0; /* aucun nouveau noeud ajoute dans l'AVL : la hauteur ne change pas */
        return racine;
    }

    /* Si la hauteur d'un sous-arbre a change, on met a jour l'equilibre en remontant */
    if (*h != 0) {
        racine->equilibre += *h;
        racine = equilibrerAVL(racine);

        /* Si l'equilibre revient a 0, la hauteur globale du sous-arbre n'a plus varie */
        if (racine->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }

    return racine;
}

/* Recherche rapide d'un accident par sa cle dans l'AVL */
NoeudAVL *rechercher_accident(NoeudAVL *racine, long long cle) {
    if (racine == NULL) {
        return NULL; /* cle absente de l'arbre */
    }
    if (cle < racine->cle) {
        return rechercher_accident(racine->fg, cle);
    }
    if (cle > racine->cle) {
        return rechercher_accident(racine->fd, cle);
    }
    return racine; /* cle trouvee */
}

/* Libere tout l'AVL (sous-arbres + vehicules + victimes + noeud) */
void liberer_avl(NoeudAVL *racine) {
    if (racine == NULL) {
        return;
    }
    /* Parcours postfixe : on libere les enfants avant le noeud parent */
    liberer_avl(racine->fg);
    liberer_avl(racine->fd);
    liberer_vehicules(racine->vehicules);
    free(racine);
}


   // PARTIE 3 : LECTURE DU CSV, AFFICHAGE LISIBLE ET MENU


/* Lit le fichier CSV (trie OU melange) et construit l'AVL des accidents */
NoeudAVL *lire_fichier_crash(char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        exit(1);
    }

    NoeudAVL *racine = NULL;
    char ligne[TAILLE_LIGNE];
    int premiere_ligne = 1; /* permet d'ignorer l'en-tete du CSV si present */
    int h = 0;              /* Indique si la hauteur change lors de l'insertion dans l'AVL */

    /* Variables temporaires pour recuperer les colonnes de chaque ligne du CSV */
    int annee;
    char id_accident[TAILLE_TEXTE];
    char id_vehicule[TAILLE_TEXTE];
    int emplacement;
    int type_usager;
    int gravite;
    int genre;
    int annee_naissance;
    int trajet;

    printf("Lecture du fichier et construction de l'AVL en cours...\n");

    while (fgets(ligne, TAILLE_LIGNE, fichier) != NULL) {
        /* Ignore la ligne d'en-tete si elle commence par "year;" */
        if (premiere_ligne == 1 && strncmp(ligne, "year;", 5) == 0) {
            premiere_ligne = 0;
        } else {
            premiere_ligne = 0;

            /* Lecture des 9 colonnes (trajet mis a 0 par defaut si non renseigné) */
            int nb_lus = sscanf(ligne, "%d;%63[^;];%63[^;];%d;%d;%d;%d;%d;%d",
                                &annee, id_accident, id_vehicule, &emplacement,
                                &type_usager, &gravite, &genre, &annee_naissance, &trajet);

            if (nb_lus >= 8) { // On n'exploite la ligne que si au moins 8 champs ont ete lus correctement
                if (nb_lus == 8) {
                    trajet = 0;
                }

                /* Calcul de l'age (-1 si annee de naissance inconnue ou invalide) */
                int age = -1;
                if (annee_naissance > 0 && annee_naissance <= annee) {
                    age = annee - annee_naissance;
                }

                long long cle = construire_cle(annee, id_accident); /* Calcule la cle unique de l'accident a partir de son annee et de son identifiant */
                racine = inserer_avl(racine, cle, annee, id_accident,
                                     id_vehicule, trajet, type_usager, genre, age, gravite, &h); // Insere l'accident dans l'AVL et met a jour la racine
            }
        }
    }

    fclose(fichier);
    printf("Construction de l'AVL terminee !\n");
    return racine;
}

/* Traduit les codes chiffres de trajet en texte lisible */
void afficher_trajet(int trajet) {
    if (trajet == 1) printf("Domicile - travail");
    else if (trajet == 2) printf("Domicile - ecole");
    else if (trajet == 3) printf("Courses");
    else if (trajet == 4) printf("Deplacement professionnel");
    else if (trajet == 5) printf("Loisirs");
    else if (trajet >= 6) printf("Autre");
    else printf("Non renseigne");
}

/* Traduit les codes chiffres de type d'usager en texte lisible */
void afficher_type_usager(int type) {
    if (type == 1) printf("Conducteur");
    else if (type == 2) printf("Passager");
    else if (type == 3) printf("Pieton");
    else printf("Inconnu");
}

/* Traduit les codes chiffres de genre en texte lisible */
void afficher_genre(int genre) {
    if (genre == 1) printf("Masculin");
    else if (genre == 2) printf("Feminin");
    else printf("Non releve");
}

/* Traduit les codes chiffres de gravite en texte lisible */
void afficher_gravite(int gravite) {
    if (gravite == 1) printf("Indemne");
    else if (gravite == 2) printf("Tue");
    else if (gravite == 3) printf("Blesse grave");
    else if (gravite == 4) printf("Blesse leger");
    else printf("Inconnue");
}

/* Affiche le detail complet d'un accident trouve dans l'AVL */
void afficher_accident(NoeudAVL *temp) {
    if (temp == NULL) {
        printf("Aucun accident trouve pour cette recherche.\n");
        return;
    }

    printf("\n====================================================\n");
    printf("Accident : annee %d | ID %s\n", temp->annee, temp->id_accident);
    printf("====================================================\n");

    /* Parcourt tous les vehicules lies a cet accident */
    ChainonVehicule *veh = temp->vehicules;
    int num_veh = 1;
    while (veh != NULL) {
        printf("\nVehicule %d [%s] | Trajet : ", num_veh, veh->id_vehicule);
        afficher_trajet(veh->trajet);
        printf("\n");

        /* Parcourt toutes les victimes presentes dans ce vehicule */
        ChainonVictime *vic = veh->victimes;
        while (vic != NULL) {
            printf("  - ");
            afficher_type_usager(vic->type_usager);
            printf(" | Genre : ");
            afficher_genre(vic->genre);
            if (vic->age >= 0) {
                printf(" | Age : %d ans", vic->age);
            } else {
                printf(" | Age : inconnu");
            }
            printf(" | Gravite : ");
            afficher_gravite(vic->gravite);
            printf("\n");

            vic = vic->suivant;
        }
        veh = veh->suivant;
        num_veh++;
    }
    printf("====================================================\n");
}

/* Menu interactif : demande l'annee (ou 0 pour quitter) puis l'ID de l'accident */
void menu_crash(NoeudAVL *racine) {
    int annee = -1; // vakeur neutre de sécurité comme pour les autres modes
    int lecture_ok;
    char id_recherche[TAILLE_TEXTE];

    do {
        printf("\n--- Menu CRASH_DATA ---\n");
        printf("Entrez l'annee de l'accident (2005 a 2024, ou 0 pour quitter) : ");
        lecture_ok = scanf("%d", &annee);

        /* Vide le reste de la ligne dans le buffer clavier (evite les boucles infinies si texte saisi) */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }

        if (lecture_ok == EOF) {
            annee = 0; /* plus rien à lire, on quitte */
        } else if (lecture_ok != 1) {
            printf("Saisie invalide, entrez un nombre entier.\n");
            annee = -1;
        } else if (annee == 0) {
            printf("Fin du mode CRASH_DATA.\n");
        } else if (annee < 2005 || annee > 2024) {
            printf("Annee invalide (doit etre entre 2005 et 2024).\n");
        } else {
            /* Annee valide : on demande l'identifiant de l'accident */
            printf("Entrez l'ID de l'accident (collision_id) : ");
            if (scanf("%63s", id_recherche) == 1) {
                while ((c = getchar()) != '\n' && c != EOF) {
                }
                long long cle = construire_cle(annee, id_recherche); // calcule la cle
                NoeudAVL *trouve = rechercher_accident(racine, cle); // Recherche le noeud correspondant a cette cle dans l'AVL
                afficher_accident(trouve);
            }
        }
    } while (annee != 0);
}

/* Point d'entree du mode CRASH_DATA */
int mode_crash_data(char *nom_fichier) {
    NoeudAVL *racine = lire_fichier_crash(nom_fichier);
    if (racine == NULL) {
        return 1; /* echec d'ouverture ou fichier vide */
    }

    menu_crash(racine);
    liberer_avl(racine); /* libere toute la memoire allouee avant de quitter le mode */
    return 0;
}

