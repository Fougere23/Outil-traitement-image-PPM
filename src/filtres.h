#ifndef FILTRES_H
#define FILTRES_H

#include "image.h"

void filtre_negatif(Image *img);
void filtre_gris(Image *img);
void filtre_flou(Image *img);
void filtre_median(Image *img);
int ecrire_ascii(const char *nom_fichier, const Image *img);

#endif
