#!/bin/bash
# Utilisation : ./traiter.sh image.pgm filtre
# Exemples    : ./traiter.sh images/test.pgm negatif
#               ./traiter.sh images/paysage.ppm ascii

# 1) Vérifier les arguments
if [ $# -ne 2 ]; then
    echo "Usage : $0 image.pgm|image.ppm filtre"
    echo "Filtres : negatif gris flou median ascii"
    exit 1
fi
ENTREE="$1"
FILTRE="$2"

if [ ! -f "$ENTREE" ]; then
    echo "Erreur : le fichier $ENTREE n'existe pas"
    exit 1
fi

# 2) Vérifier que l'outil de conversion PNG est installé
if ! command -v pnmtopng > /dev/null; then
    echo "Erreur : installez netpbm avec : sudo apt install netpbm"
    exit 1
fi

# 3) Compiler le programme C
make -s || { echo "Erreur de compilation"; exit 1; }

# 4) Image "avant" en PNG pour le navigateur
pnmtopng "$ENTREE" > web/avant.png

# 5) Appliquer le filtre et préparer la partie "après" de la page
if [ "$FILTRE" = "ascii" ]; then
    # ascii produit un fichier texte : on l'affiche dans une balise <pre>
    ./convert "$ENTREE" web/ascii.txt ascii || { echo "Erreur : le filtre a échoué"; exit 1; }
    APRES="<figure><pre>$(cat web/ascii.txt)</pre><figcaption>Après (ASCII-art)</figcaption></figure>"
    COMPARAISON=""
else
    # les autres filtres produisent une image, dans le même format que l'entrée
    EXT="${ENTREE##*.}"
    SORTIE="web/sortie.$EXT"
    ./convert "$ENTREE" "$SORTIE" "$FILTRE" || { echo "Erreur : le filtre a échoué"; exit 1; }
    pnmtopng "$SORTIE" > web/apres.png
    rm -f "$SORTIE"
    APRES='<figure><img src="apres.png" alt="Après"><figcaption>Après</figcaption></figure>'
    COMPARAISON='<h2>Comparaison avec curseur</h2>
  <div class="comparaison">
    <img src="apres.png" id="fond" alt="Après">
    <div id="calque"><img src="avant.png" id="dessus" alt="Avant"></div>
  </div>
  <br>
  <input type="range" id="curseur" min="0" max="100" value="50">'
fi

# 6) Générer la page HTML
cat > web/index.html <<HTML
<!DOCTYPE html>
<html lang="fr">
<head>
<meta charset="UTF-8">
<title>TERANGA - Avant / Après</title>
<style>
  body { font-family: sans-serif; text-align: center; background: #f4f4f4; }
  .images { display: flex; justify-content: center; gap: 30px; flex-wrap: wrap; }
  figure { margin: 0; }
  img { max-width: 400px; width: 100%; image-rendering: pixelated; border: 1px solid #999; }
  pre { font-family: monospace; font-size: 8px; line-height: 8px; background: #fff;
        border: 1px solid #999; padding: 5px; text-align: left; margin: 0; }
  .comparaison { position: relative; display: inline-block; margin-top: 30px; }
  .comparaison img { display: block; }
  #calque { position: absolute; top: 0; left: 0; height: 100%; overflow: hidden; width: 50%; }
  #calque img { max-width: none; }
  input[type=range] { width: 400px; max-width: 100%; }
</style>
</head>
<body>
  <h1>Filtre : $FILTRE</h1>
  <p>Image : $(basename "$ENTREE")</p>

  <div class="images">
    <figure><img src="avant.png" alt="Avant"><figcaption>Avant</figcaption></figure>
    $APRES
  </div>

  $COMPARAISON

  <script>
    const curseur = document.getElementById("curseur");
    if (curseur) {   /* pas de curseur pour l'ASCII-art */
      const calque = document.getElementById("calque");
      const fond   = document.getElementById("fond");
      const dessus = document.getElementById("dessus");
      function maj() {
        dessus.style.width = fond.clientWidth + "px";   /* même taille que l'image du fond */
        calque.style.width = curseur.value + "%";        /* on montre une partie de "avant" */
      }
      curseur.addEventListener("input", maj);
      window.addEventListener("resize", maj);
      fond.addEventListener("load", maj);
      maj();
    }
  </script>
</body>
</html>
HTML

echo "Terminé ! Ouvrez web/index.html dans le navigateur."
