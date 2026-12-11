Projet Crash Tech


Ce projet est un programme en C pour exploiter et analyser les données des accidents de la route survenus en France entre 2005 et 2024.

Concrètement, notre code sert à lire des fichiers '.csv' contenant les informations des personnes impliquées dans des accidents, puis à proposer des menus interactifs en ligne de commande pour :
Obtenir un bilan par année (`YEAR_DATA`) : consulter le nombre total d'accidents d'une année donnée et la répartition des personnes selon leur gravité (indemne, tué, blessé grave, blessé léger).
Analyser la répartition par âge (`AGE_DATA`) : calculer l'âge des personnes au moment de l'accident, afficher une pyramide des âges en pourcentages avec des étoiles, et filtrer par type d'usager, par genre ou en combinant les deux (par exemple les femmes piétonnes).
Retrouver le détail d'un accident (`CRASH_DATA`) : rechercher un accident précis à partir de son année et de son identifiant (`collision_id`) afin d'afficher les véhicules impliqués, leur motif de trajet et la liste des victimes associées.

Le code est découpé en plusieurs fichiers modulaires en C afin d'être clair, maintenable et facile à expliquer, avec une gestion mémoire rigoureuse (`malloc` / `free`) et une compatibilité avec les fichiers CSV non triés.


Pour compiler : make 

Pour executer :

                mode year_data : ./exec YEAR_DATA nom_fichier.csv

                mode age_data : ./exec AGE_DATA nom_fichier.csv
                
                mode crash_data : ./exec CRASH_DATA nom_fichier.csv
                

Auteur : Djibril Martins, Evan Hirtz.
