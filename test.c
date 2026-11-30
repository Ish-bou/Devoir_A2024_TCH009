#define _CRT_SECURE_NO_WARNINGS
#include "test.h"
#include "matrac_lib.h"
#include <stdio.h>
#include "config.h"
#include <assert.h>
#include <math.h> // valeur absolue de l'écart


/* Vérifie trois angles connus : 0° donne 0 radian, 90° donne π/2 et 180° donne π.
 La tolérance tient compte de l’arrondi.*/

void test_convertir_en_radian(void) {

    assert(fabs(convertir_en_radian(180) - 3.14) < 0.005); //on tient compte de l’arrondi au centième
    assert(convertir_en_radian(0) == 0);
    assert(fabs(convertir_en_radian(90) - 1.57) < 0.005);
}


/* Fait varier la latitude, la longitude, l'altitude et les 3 trois.*/


void test_distance_entre_2_points(void) {
    assert(fabs(distance_entre_2_points(45.37, 75.80, 45.38, 75.80, 100, 100) - 1.11) < 0.005);  // seule la latitude change
    assert(fabs(distance_entre_2_points(45.37, 75.80, 45.37, 75.81, 100, 100) - 0.78) < 0.005);  // seule la longitude change
    assert(fabs(distance_entre_2_points(45.37, 75.80, 45.37, 75.80, 100, 1000) - 0.90) < 0.005);  // 900 m de différence en altitude
    assert(fabs(distance_entre_2_points(45.37, 75.80, 45.38, 75.81, 100, 1000) - 1.63) < 0.005);  // la latitude, la longitude et l’altitude changent
}

/* Affiche les valeurs de 1 à 5, puis seulement les trois premières.
 * Avec une taille de 0 ou de -1, aucune valeur ne doit apparaître. */

void test_afficher_afficher_tableau(void) {
    double valeurs[] = {1, 2, 3, 4, 5};
    puts("Taille 5 : attendu 1.00 a 5.00, une valeur par ligne.");
    afficher_tableau(valeurs, 5); // vérifier à l’écran que les cinq valeurs sont sur cinq lignes
    puts("Taille 3 : attendu 1.00 a 3.00, une valeur par ligne.");
    afficher_tableau(valeurs, 3); //  seules les trois premières doivent apparaître
    puts("Taille 0 : aucune valeur avant le prochain message.");
    afficher_tableau(valeurs, 0);
    puts("Taille -1 : aucune valeur avant le prochain message.");
    afficher_tableau(valeurs, -1); //aucun nombre ne doit apparaître
    puts("Fin du test visuel.");
}

/* Vérifie le nombre de points lus et le retour -1 si le fichier est absent.
 * Avec une limite de 4 points, la cinquième case doit garder sa valeur témoin (-999). */

void test_lire_donnees_gps(void) {
    double latitudes[NB_MAX_POINT];
    double longitudes[NB_MAX_POINT];
    double altitudes[NB_MAX_POINT];
    int n; // nombre de points lus dans le fichier

    // Les valeurs attendues de données de test1.txt.
    double lat_att[] = {45.372129, 45.372199, 45.371998, 45.371336};
    double lon_att[] = {-75.801164, -75.800813, -75.800665, -75.800257};
    double alt_att[] = {65.0, 65.0, 65.5, 65.5};

    n = lire_donnees_gps("test1.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 10);
    n = lire_donnees_gps("4juillet.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 2482);
    n = lire_donnees_gps("test99.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == -1);  // fichier est absent, la fonction retourne -1

    latitudes[4] = longitudes[4] = altitudes[4] = -999;  // on vérifie que la cinquième case garde la valeur
    int taille = lire_donnees_gps("test1.txt", latitudes, longitudes, altitudes, 4);
    assert(taille == 4);  // demande de lire seulement les quatres premiers points
    for (int i = 0; i < taille; i++) { // on compare les points lus avec le point de même indice dans les valeurs attendues
        assert(fabs(latitudes[i] - lat_att[i]) < 0.0000005);
        assert(fabs(longitudes[i] - lon_att[i]) < 0.0000005);
        assert(altitudes[i] == alt_att[i]);
    }
    assert(latitudes[4] == -999 && longitudes[4] == -999 && altitudes[4] == -999);
}


/* Vérifie la distance sur toute la trace (0,45 km), puis entre les points 3 et 6 (0,20 km).
 * Des indices invalides ou identiques doivent donner 0. */

void test_distance_totale(void) {
    double latitudes[NB_MAX_POINT];
    double longitudes[NB_MAX_POINT];
    double altitudes[NB_MAX_POINT];
    int n; // nombre de points lus dans le fichier

    n = lire_donnees_gps("test1.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 10);
    assert(fabs(distance_totale(latitudes, longitudes, altitudes, n, 0, 9) - 0.45) < 0.005);  // les indices 0 à 9 couvrent toute la petite trace
    assert(fabs(distance_totale(latitudes, longitudes, altitudes, n, 3, 6) - 0.20) < 0.005);
    assert(distance_totale(latitudes, longitudes, altitudes, n, 6, 3) == 0);  // le début est après la fin
    assert(distance_totale(latitudes, longitudes, altitudes, n, -1, 6) == 0);
    assert(distance_totale(latitudes, longitudes, altitudes, n, 20, 6) == 0);
    assert(distance_totale(latitudes, longitudes, altitudes, n, 3, 16) == 0); // le dernier indice valide est 9
    assert(distance_totale(latitudes, longitudes, altitudes, n, 3, -1) == 0);
    assert(distance_totale(latitudes, longitudes, altitudes, n, 3, 3) == 0); // on part et on arrive au même point
    n = lire_donnees_gps("4juillet.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 2482);
    assert(fabs(distance_totale(latitudes, longitudes, altitudes, n, 100, 1000) - 36.35) < 0.005);
}

/* Additionne seulement les montées : dans test1.txt, 0,5 m + 1,5 m donnent 2,0 m d’ascension. */

void test_ascension(void) {
    double latitudes[NB_MAX_POINT];
    double longitudes[NB_MAX_POINT];
    double altitudes[NB_MAX_POINT];
    int n; // nombre de points lus dans le fichier

    n = lire_donnees_gps("test1.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 10);
    assert(fabs(ascension(altitudes, n) - 2.0) < 0.05);
    assert(ascension(altitudes, 0) == 0);   // si la taille est nulle, on obtient 0
    assert(ascension(altitudes, -2) == 0);  // si la taille est négative, on obtient aussi 0
    n = lire_donnees_gps("4juillet.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 2482);
    assert(fabs(ascension(altitudes, n) - 1368.8) < 0.05); // on additionne les montées de la grande trace, en mètres
}

/* Compare deux fenêtres : 1 segment de chaque côté donne 1,194 %, et 3 donnent 0,599 %.
 * Une fenêtre invalide doit donner 0. */

void test_pente_maximale(void) {
    double latitudes[NB_MAX_POINT];
    double longitudes[NB_MAX_POINT];
    double altitudes[NB_MAX_POINT];
    int n; // nombre de points lus dans le fichier

    n = lire_donnees_gps("test1.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 10);
    assert(fabs(pente_maximale(latitudes, longitudes, altitudes, n, 3) - 0.599) < 0.0005);
    assert(fabs(pente_maximale(latitudes, longitudes, altitudes, n, 1) - 1.194) < 0.0005);
    assert(pente_maximale(latitudes, longitudes, altitudes, n, 10) == 0);  // la fenêtre est trop grande
    assert(pente_maximale(latitudes, longitudes, altitudes, n, -2) == 0);
    assert(pente_maximale(latitudes, longitudes, altitudes, n, 0) == 0);
    n = lire_donnees_gps("4juillet.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 2482);
    assert(fabs(pente_maximale(latitudes, longitudes, altitudes, n, 50) - 6.116) < 0.0005);
}

/* Vérifie que la fonction trouve l’altitude la plus basse (65 m dans test1.txt) et retourne 1.
 * Pour une taille nulle ou négative, le résultat et le code de retour valent 0. */

void test_minimum_tableau(void) {
    double latitudes[NB_MAX_POINT];
    double longitudes[NB_MAX_POINT];
    double altitudes[NB_MAX_POINT];
    int n;  // nombre de points lus dans le fichier

    n = lire_donnees_gps("test1.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 10);
    double valeur = -1;
    assert(minimum_tableau(altitudes, n, &valeur) == 1);
    assert(valeur == 65);

    assert(minimum_tableau(altitudes, 0, &valeur) == 0);
    assert(valeur == 0);  // si la taille est invalide, la fonction écrit 0
    valeur = -1;
    assert(minimum_tableau(altitudes, -2, &valeur) == 0);
    assert(valeur == 0);  // si la taille est invalide, la fonction écrit 0

    n = lire_donnees_gps("4juillet.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 2482);
    assert(minimum_tableau(altitudes, n, &valeur) == 1);
    assert(fabs(valeur - 789.9) < 0.05);
}

/* Vérifie que la fonction trouve l’altitude la plus haute (67 m dans test1.txt) et retourne 1.
 * Pour une taille nulle ou négative, le résultat et le code de retour valent 0. */

void test_maximum_tableau(void) {
    double latitudes[NB_MAX_POINT];
    double longitudes[NB_MAX_POINT];
    double altitudes[NB_MAX_POINT];
    int n;  // nombre de points lus dans le fichier

    n = lire_donnees_gps("test1.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 10);
    double valeur = -1;
    assert(maximum_tableau(altitudes, n, &valeur) == 1);
    assert(valeur == 67);

    assert(maximum_tableau(altitudes, 0, &valeur) == 0);
    assert(valeur == 0);  // si la taille est invalide, la fonction écrit 0
    valeur = -1;
    assert(maximum_tableau(altitudes, -2, &valeur) == 0);
    assert(valeur == 0);  // si la taille est invalide, la fonction écrit 0

    n = lire_donnees_gps("4juillet.txt", latitudes, longitudes, altitudes, NB_MAX_POINT);
    assert(n == 2482);
    assert(maximum_tableau(altitudes, n, &valeur) == 1);
    assert(fabs(valeur - 1556.0) < 0.05);
}
