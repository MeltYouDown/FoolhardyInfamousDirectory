#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <strings.h>
#include <string.h>

#define MAXBUFFER 80

int main () {
	int jour ;
	int heure ;
	int minute ;

	int idx_quartier ;
	int idx_ville ;
	int idx_temps ;
	int idx_mois ;
	int idx_erreur ;

	int vent ;
	int humidite ;
	int temperature ;
	int uv ;
	char buffer [MAXBUFFER] ;
	

	char * quartier [] = {"Nord", "Sud", "Est", "Ouest", "Nord-Est", "Nord-Ouest", "Sud-Est", "Sud-Ouest", "Centre"} ;
	char * ville [] = {"Cergy", "Argenteuil", "Herblay", "Eragny", "Andresy", "Acheres", "Neuville", "Pontoise"} ;
	char * temps [] = {"pluie fine", "averse", "neige", "couvert", "orage", "brouillard", "eclaircie"} ;
	char * mois [] = {"janvier", "fevrier", "mars", "avril", "mai", "juillet", "aout", "septembre", "octobre", "novembre", "decembre"} ;
	char * erreur [] = {"DE CONNEXION", "DE CALCUL", "DE MESURE", "INCONNUE", "DE PARAMETRAGE", } ;

	//srand (time (NULL)) ; 
	srand (3) ; // on initialise la graine du générateur a une valeur fixe pour avoir une simulation deterministe
	
	int i=1;
	while (++i<=100) {
		bzero (buffer, MAXBUFFER) ;
		jour = random () % 28 ;
		idx_mois = random () % 11 ;
		heure = random () % 24 ;
		minute = random () % 60 ;
		idx_ville = random () % 8 ;
		idx_quartier = random () % 9 ;

		sprintf (buffer, "%s:%s:%d:%s:%dh%dmn", ville [idx_ville], quartier [idx_quartier], 1 + jour, mois [idx_mois], heure, minute) ;

		/* Une fois sur 100, le capteur genere une erreur*/
		if ((random () % 100) == 0) {
			write (2, buffer, strlen (buffer)) ;
			bzero (buffer, MAXBUFFER) ;
			idx_erreur = random () % 5 ;
			sprintf (buffer, ":ERREUR %s\n", erreur [idx_erreur]) ;
			write (2, buffer, strlen (buffer)) ;
		}
		else {
			write (1, buffer, strlen (buffer)) ;
			bzero (buffer, MAXBUFFER) ;
			idx_temps = random () % 7 ;
			vent = random () % 200 ;
			humidite = random () % 100 ;
			temperature = -20 + random () % 40 ;
			uv = random () % 5 ;
			sprintf (buffer, ":%s:%d:%d:%d:%d\n", temps [idx_temps], vent, humidite, temperature, uv) ;
			write (1, buffer, strlen (buffer)) ;
		}
	}

	return 0 ;
}

