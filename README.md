# Outil de traitement d'images PGM/PPM — Équipe TERANGA

Programme en C qui applique des filtres sur des images au format **PGM** (niveaux de gris) et **PPM** (couleur), avec un script qui affiche le résultat avant/après dans une page web.

## L'équipe

| Membre | Rôle | Travail |
|---|---|---|
| Bryan LENDERS | Coordinateur | Dépôt GitHub, planning, Pull Requests |
| Seynabou GUEYE | Productrice | Programme C : lecture/écriture des images et filtres |
| Mariama FAYE | Distributrice | Makefile, script Bash, page HTML avant/après |
| Aliou GNING | Éditeur | README, images de test, rapport, relecture |

## Organisation du projet

```
Outil-traitement-image-PPM/
├── src/        code C (image.c, image.h, filtres.c, filtres.h, main.c)
├── web/        page HTML générée (avant/après)
├── images/     images de test PGM et PPM
├── Makefile    compilation
├── traiter.sh  script : filtre + conversion PNG + page HTML
└── README.md
```

## Installation

Le projet fonctionne sous **Linux** ou **Windows avec WSL (Ubuntu)**.

```bash
sudo apt update
sudo apt install -y build-essential valgrind netpbm
```

## Compilation

```bash
make          # compile le programme ./convert
make clean    # supprime les fichiers générés
```

## Utilisation

### Le programme C

```bash
./convert entree sortie filtre
```

Exemples :

```bash
./convert images/degrade.pgm sortie.pgm negatif
./convert images/arcenciel.ppm sortie.ppm gris
./convert images/bruit.pgm sortie.pgm median
./convert images/degrade.pgm dessin.txt ascii   # ascii écrit un fichier texte
```

### Le script avec la page web avant/après

```bash
./traiter.sh images/arcenciel.ppm flou
```

Ouvrir ensuite `web/index.html` dans un navigateur (sous WSL : `explorer.exe web/index.html`).
La page montre l'image avant et après, avec un curseur pour comparer.

## Filtres disponibles

| Filtre | Commande | Description |
|---|---|---|
| Négatif | `negatif` | Inverse les valeurs : le noir devient blanc et le blanc devient noir |
| Niveaux de gris | `gris` | Transforme une image couleur en gris (0,299 R + 0,587 V + 0,114 B) |
| Flou | `flou` | Chaque pixel devient la moyenne de ses voisins (carré 3×3) |
| Médiane | `median` | Chaque pixel devient la valeur du milieu de ses voisins triés : enlève le bruit |
| ASCII-art | `ascii` | Dessine l'image avec des caractères dans un fichier texte |

## Formats d'image

- **PGM (P5)** : image en niveaux de gris, 1 octet par pixel.
- **PPM (P6)** : image en couleur, 3 octets par pixel (rouge, vert, bleu).

Les images peuvent être créées avec GIMP (*Exporter sous… → .pgm/.ppm → Raw*) ou avec netpbm (`jpegtopnm photo.jpg > photo.ppm`).

## Vérification de la mémoire

```bash
make valgrind
```

Résultat attendu : `All heap blocks were freed -- no leaks are possible`.