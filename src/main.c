#include <stdio.h>
#include <string.h>
#include "image.h"
#include "filtres.h"

/* Utilisation : ./convert entree sortie filtre
   Exemple     : ./convert photo.pgm resultat.pgm negatif
   Pour ascii, la sortie est un fichier texte : ./convert photo.pgm dessin.txt ascii */
int main(int argc, char *argv[])
{
    /* 1) vérifier le nombre d'arguments */
    if (argc != 4) {
        fprintf(stderr, "Usage : %s entree sortie filtre\n", argv[0]);
        fprintf(stderr, "Filtres disponibles : negatif gris flou median ascii\n");
        return 1;
    }
    const char *entree = argv[1];
    const char *sortie = argv[2];
    const char *filtre = argv[3];

    /* 2) lire l'image */
    Image *img = lire_image(entree);
    if (img == NULL)
        return 1;

    /* 3) cas particulier : ascii écrit un fichier texte, pas une image */
    if (strcmp(filtre, "ascii") == 0) {
        int ok = ecrire_ascii(sortie, img);
        liberer_image(img);
        if (!ok)
            return 1;
        printf("ASCII-art écrit dans %s\n", sortie);
        return 0;
    }

    /* 4) appliquer le bon filtre */
    if (strcmp(filtre, "negatif") == 0) {
        filtre_negatif(img);
    } else if (strcmp(filtre, "gris") == 0) {
        filtre_gris(img);
    } else if (strcmp(filtre, "flou") == 0) {
        filtre_flou(img);
    } else if (strcmp(filtre, "median") == 0) {
        filtre_median(img);
    } else {
        fprintf(stderr, "Erreur : filtre inconnu \"%s\"\n", filtre);
        liberer_image(img);
        return 1;
    }

    /* 5) écrire le résultat */
    if (!ecrire_image(sortie, img)) {
        liberer_image(img);
        return 1;
    }

    liberer_image(img);
    printf("Filtre \"%s\" appliqué : %s -> %s\n", filtre, entree, sortie);
    return 0;
}
