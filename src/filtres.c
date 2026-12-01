#include "filtres.h"

/* Négatif : chaque valeur devient (valeur_max - valeur).
   Le noir devient blanc, le blanc devient noir.
   Marche pour PGM (1 canal) et PPM (3 canaux). */
void filtre_negatif(Image *img)
{
    int total = img->largeur * img->hauteur * img->canaux;
    for (int i = 0; i < total; i++) {
        img->pixels[i] = img->valeur_max - img->pixels[i];
    }
}

/* Niveaux de gris : pour chaque pixel couleur (R, V, B),
   on calcule une seule valeur de gris et on la met dans les 3 canaux.
   Formule standard : gris = 0.299*R + 0.587*V + 0.114*B
   (l'oeil est plus sensible au vert, donc il compte plus).
   Une image PGM est déjà en gris : on ne change rien. */
void filtre_gris(Image *img)
{
    if (img->canaux == 1)
        return;

    int nb_pixels = img->largeur * img->hauteur;
    for (int i = 0; i < nb_pixels; i++) {
        unsigned char *p = &img->pixels[i * 3];   /* p[0]=R, p[1]=V, p[2]=B */
        unsigned char gris = (unsigned char)(0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2]);
        p[0] = gris;
        p[1] = gris;
        p[2] = gris;
    }
}