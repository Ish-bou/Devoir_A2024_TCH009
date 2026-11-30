/*  Programme d'analyse (simple) de trace GPS.
	Auteur: David Marche
	Date : Septembre 2013

	Ce programme permet de lire un fichier de trace GPS et de realiser les calculs d’analyse suivants sur les données
	récupérées:
		- Distance totale parcourue
		- Ascension totale realisee
		- Altitude maximum/minimum atteinte
		- Pente maximale du parcours

	Supposition de simplification du probleme:
		- La trace se passe dans une seule journee. Calcul de temps seulement sur Heure,minute,seconde.
		- Le fichier de points doit se trouver dans le repertoire du projet

*/

#define _CRT_SECURE_NO_WARNINGS
#define TEST 0

// Librairies standard
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Librairies du projet
#include "config.h"
#include "test.h"
#include "menu.h"
#include "matrac_lib.h"
#include "menu.h"

/* ---------------------------------------------------------------------------------------------------------------------
	Fonction: charger
	Auteur:
	Description:
		Cette fonction saisit un nom de fichier de données GPS et charge
		les latitudes, les longitudes et les altitudes dans les tableaux
		fournis en paramètres. Le format du fichier est le suivant:

		No,Latitude,Longitude,Altitude,Date,Time
		1,49.192273,-123.178443,-44.6,2013/06/21,11:02:00
		2,49.192272,-123.178318,-44.6,2013/06/21,11:02:03
		3,49.192184,-123.178061,-41.7,2013/06/21,11:02:10
		...

	Parametres:
		tab_latitudes     Tableau à remplir avec les latitudes.
		tab_longitudes    Tableau à remplir avec les longitudes.
		tab_altitudes     Tableau à remplir avec les altitudes en mètres.
		taille_max        Nombre maximal de points pouvant être chargés.

	Valeur de retour:
		Le nombre de points lus, 0 si aucun point n'est chargé,
		ou -1 en cas d'erreur de saisie ou de lecture.

	Effets de bord:
		Pour chaque point chargé, la fonction remplit une case au même
		indice dans tab_latitudes, tab_longitudes et tab_altitudes.
		Le contenu de ces trois tableaux est modifié.

	Cas particuliers:
		Si le fichier ne peut pas être lu, la fonction retourne -1.
		Si le fichier contient plus de taille_max points valides,
		seuls les taille_max premiers sont chargés.
*/
int charger(double tab_latitudes[], double tab_longitudes[], double tab_altitudes[], int taille_max);

/* ---------------------------------------------------------------------------------------------------------------------
	Fonction: afficher
	Auteur:
	Description:
		Cette fonction affiche les données de la trace présente en mémoire.
		La première ligne indique le contenu des colonnes:
		index      latitude     longitude   altitude

	Parametres:
		tab_latitudes     Tableau des latitudes à afficher.
		tab_longitudes    Tableau des longitudes à afficher.
		tab_altitudes     Tableau des altitudes à afficher, en mètres.
		taille            Nombre de points valides présents dans les tableaux.

	Valeur de retour:
		Aucune (void).

	Effets de bord:
		Affiche les données dans la console. Aucun paramètre n'est modifié.

	Cas particulier:
		Quand la taille est nulle ou négative, seule la ligne d'en-tête
		est affichée.
*/
void afficher(double tab_latitudes[], double tab_longitudes[], double tab_altitudes[], int taille);

/* ---------------------------------------------------------------------------------------------------------------------
	Fonction: analyser
	Auteur:
	Description:
		Cette fonction affiche l'analyse de la trace. Elle affiche la distance totale parcourue, l'ascension effectuee,
		l'altidude maximale et minimale.
	Parametres:
		tab_latitudes		tableau des valeurs de latitude
		tab_longitudes		tableau des valeurs de longitude
		tab_altitudes		tableau des valeurs d'altitude
		taille			    nombre de valeurs presentes dans les tableaux
	Valeur de retour:
		Aucune.
	Cas particulier:
		Si la valeur de la taille est nulle ou negative, les valeurs affichees seront vides.

*/
void analyser(double tab_latitudes[], double tab_longitudes[], double tab_altitudes[], int taille);

/* ---------------------------------------------------------------------------------------------------------------------
	Fonction: calculer
	Auteur:
	Description:
		Cette fonction demande la taille de la fenêtre de calcul et affiche
		la pente maximale de la trace en pourcentage. La taille de la fenêtre
		correspond au nombre de segments pris de chaque côté du point central.

	Parametres:
		tab_latitudes     Latitudes utilisées pour calculer les distances.
		tab_longitudes    Longitudes utilisées pour calculer les distances.
		tab_altitudes     Altitudes utilisées pour calculer les distances
						  et les différences de hauteur.
		taille            Nombre de points valides de la trace.

	Valeur de retour:
		Aucune (void).

	Effets de bord:
		Lit la taille de la fenêtre au clavier et écrit dans la console.
		Aucun paramètre n'est modifié.

	Cas particulier:
		Si la lecture de l'entier échoue, la fonction affiche un message
		et revient au menu.
*/
void calculer(double tab_latitudes[], double tab_longitudes[], double tab_altitudes[], int taille);

// Programme principal


#if TEST == 1
/* ---------------------------------------------------------------------------------------------------------------------
	Fonction: main
	Description:
		Exécute les fonctions de test et affiche un message lorsque
		tous les tests se terminent normalement.

	Parametres:
		Aucun.

	Valeur de retour:
		0 si l'exécution atteint la fin de la fonction.

	Effets de bord:
		Les tests lisent des fichiers GPS et écrivent dans la console.
		Aucun paramètre à modifier.
*/
int main(void) {
	test_convertir_en_radian();
	test_distance_entre_2_points();
	test_afficher_afficher_tableau();
	test_lire_donnees_gps();
	test_distance_totale();
	test_ascension();
	test_pente_maximale();
	test_minimum_tableau();
	test_maximum_tableau();

	printf("\nTous les tests automatiques ont reussi.\n");
}
#endif

#if TEST == 0

/* ---------------------------------------------------------------------------------------------------------------------
	Fonction: main
	Description:
		Affiche le menu et exécute l'action choisie par l'utilisateur.
		Conserve les points chargés dans trois tableaux et répète le menu
		jusqu'à ce que l'utilisateur choisisse Quitter.

	Parametres:
		Aucun.

	Valeur de retour:
		EXIT_SUCCESS lorsque l'utilisateur quitte le programme.

	Effets de bord:
		Lit les choix au clavier et affiche le menu et les résultats
		dans la console. Aucun paramètre à modifier.
*/
int main(void)
{
	double latitudes[NB_MAX_POINT];
	double altitudes[NB_MAX_POINT];
	double longitudes[NB_MAX_POINT];
	int nb_points=0;
	int choix;


	do {
		choix = afficher_menu();


		switch (choix) {
			case CHARGER:
				nb_points = charger(latitudes, longitudes, altitudes, NB_MAX_POINT);
				break;

			case AFFICHER:
				afficher(latitudes, longitudes, altitudes, nb_points);
				break;

			case ANALYSER:
				analyser(latitudes, longitudes, altitudes, nb_points);
				break;

			case CALCULER:
				calculer(latitudes, longitudes, altitudes, nb_points);
				break;

			case QUITTER:
				break;

			default:
				printf("Choix invalide.\n");
		}
	} while (choix != QUITTER);


	return EXIT_SUCCESS;
}
#endif
void afficher(double tab_latitudes[], double tab_longitudes[],
			  double tab_altitudes[], int taille) {
	printf("| %5s | %10s | %11s | %12s |\n",
		   "index", "latitude", "longitude", "altitude");
	for (int i = 0; i < taille; i++) {
		printf("| %5d | %10.6f | %11.6f | %12.6f |\n",
			   i, tab_latitudes[i], tab_longitudes[i], tab_altitudes[i]);
	}
}
int charger(double tab_latitudes[], double tab_longitudes[],
			double tab_altitudes[], int taille_max) {
	char nom_fichier[LONGUEUR_MAX_NOM_FICHIER];
	char reste_ligne[LONGUEUR_MAX_LIGNE];
	int i = 0;

	// Le scanf du menu laisse la fin de sa ligne dans l'entrée.
	fgets(reste_ligne, LONGUEUR_MAX_LIGNE, stdin);

	printf("Nom du fichier GPS : ");
	if (fgets(nom_fichier, LONGUEUR_MAX_NOM_FICHIER, stdin) == NULL) {
		return -1;
	}

	while (nom_fichier[i] != '\n' && nom_fichier[i] != '\0') {
		i++;
	}
	if (i == 0 || i == LONGUEUR_MAX_NOM_FICHIER - 1) {
		return -1;
	}
	nom_fichier[i] = '\0';

	return lire_donnees_gps(nom_fichier, tab_latitudes, tab_longitudes,
						  tab_altitudes, taille_max);
}
void calculer(double tab_latitudes[], double tab_longitudes[],
			  double tab_altitudes[], int taille) {
	int taille_fenetre;
	char ligne[LONGUEUR_MAX_LIGNE];

	printf("Taille de la fenetre : ");
	if (scanf("%d", &taille_fenetre) != 1) {
		fgets(ligne, LONGUEUR_MAX_LIGNE, stdin);
		printf("Entre un nombre entier.\n");
		return;
	}

	double pente = pente_maximale(tab_latitudes, tab_longitudes,
								 tab_altitudes, taille, taille_fenetre);

	printf("Pente maximale : %lf %s\n", pente, "%");
}

void analyser(double tab_latitudes[], double tab_longitudes[],
			  double tab_altitudes[], int taille) {
	double minimum;
	double maximum;
	double distance;
	double montee;

	if (taille <= 0) {
		printf("Distance totale (km) :\n");
		printf("Ascension totale (m) :\n");
		printf("Altitude minimale (m) :\n");
		printf("Altitude maximale (m) :\n");
		return;
	}

	distance = distance_totale(tab_latitudes, tab_longitudes,
							   tab_altitudes, taille, 0, taille - 1);
	montee = ascension(tab_altitudes, taille);

	minimum_tableau(tab_altitudes, taille, &minimum);
	maximum_tableau(tab_altitudes, taille, &maximum);

	printf("Distance totale : %lf km\n", distance);
	printf("Ascension totale : %lf m\n", montee);
	printf("Altitude minimale : %lf m\n", minimum);
	printf("Altitude maximale : %lf m\n", maximum);
}
