#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
/* Flou : chaque pixel devient la moyenne de lui-même et de ses voisins
   (un carré de 3x3 pixels autour de lui).
   On travaille sur une COPIE de l'image, sinon on utiliserait des pixels
   déjà modifiés pour calculer les suivants. */
void filtre_flou(Image *img)
{
    int L = img->largeur, H = img->hauteur, C = img->canaux;
    size_t taille = (size_t)L * H * C;

    /* 1) copie des pixels d'origine */
    unsigned char *copie = malloc(taille);
    if (copie == NULL)
        return;
    memcpy(copie, img->pixels, taille);

    /* 2) pour chaque pixel (x, y) et chaque canal c */
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < L; x++) {
            for (int c = 0; c < C; c++) {
                int somme = 0, nb = 0;
                /* parcourir les voisins de (x-1, y-1) à (x+1, y+1) */
                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        int nx = x + dx, ny = y + dy;
                        if (nx >= 0 && nx < L && ny >= 0 && ny < H) {  /* rester dans l'image */
                            somme += copie[(ny * L + nx) * C + c];
                            nb++;
                        }
                    }
                }
                img->pixels[(y * L + x) * C + c] = somme / nb;
            }
        }
    }

    /* 3) libérer la copie */
    free(copie);
}

/* Médiane : chaque pixel devient la valeur du MILIEU de ses voisins (3x3),
   une fois rangés du plus petit au plus grand.
   Cela enlève les petits points isolés (le "bruit") sans trop flouter. */
void filtre_median(Image *img)
{
    int L = img->largeur, H = img->hauteur, C = img->canaux;
    size_t taille = (size_t)L * H * C;

    unsigned char *copie = malloc(taille);
    if (copie == NULL)
        return;
    memcpy(copie, img->pixels, taille);

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < L; x++) {
            for (int c = 0; c < C; c++) {
                unsigned char voisins[9];
                int nb = 0;

                /* 1) récupérer les voisins (9 au maximum) */
                for (int dy = -1; dy <= 1; dy++) {
                    for (int dx = -1; dx <= 1; dx++) {
                        int nx = x + dx, ny = y + dy;
                        if (nx >= 0 && nx < L && ny >= 0 && ny < H) {
                            voisins[nb] = copie[(ny * L + nx) * C + c];
                            nb++;
                        }
                    }
                }

                /* 2) les trier (tri par insertion) */
                for (int i = 1; i < nb; i++) {
                    unsigned char v = voisins[i];
                    int j = i - 1;
                    while (j >= 0 && voisins[j] > v) {
                        voisins[j + 1] = voisins[j];
                        j--;
                    }
                    voisins[j + 1] = v;
                }

                /* 3) prendre la valeur du milieu */
                img->pixels[(y * L + x) * C + c] = voisins[nb / 2];
            }
        }
    }

    free(copie);
}

/* ASCII-art : écrit l'image dans un fichier TEXTE.
   Chaque pixel (ou petit groupe de pixels) devient un caractère :
   pixel foncé -> caractère "rempli" (@), pixel clair -> espace.
   Renvoie 1 si tout va bien, 0 sinon. */
int ecrire_ascii(const char *nom_fichier, const Image *img)
{
    const char *caracteres = "@%#*+=-:. ";   /* du plus foncé au plus clair */
    int nb_car = 10;

    /* pour une grande image, on prend 1 pixel sur "pas"
       pour obtenir au maximum 100 caractères par ligne */
    int pas = img->largeur / 100 + 1;

    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) {
        fprintf(stderr, "Erreur : impossible de créer %s\n", nom_fichier);
        return 0;
    }

    /* un caractère est 2 fois plus haut que large : on saute 2 fois plus de lignes */
    for (int y = 0; y < img->hauteur; y += pas * 2) {
        for (int x = 0; x < img->largeur; x += pas) {
            unsigned char *p = &img->pixels[(y * img->largeur + x) * img->canaux];
            int gris;
            if (img->canaux == 1)
                gris = p[0];
            else
                gris = (int)(0.299 * p[0] + 0.587 * p[1] + 0.114 * p[2]);

            int indice = gris * (nb_car - 1) / img->valeur_max;   /* 0 à 9 */
            fputc(caracteres[indice], f);
        }
        fputc('\n', f);
    }

    fclose(f);
    return 1;
}
