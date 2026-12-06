# La revanche de Snoopy

Jeu console en C99.Le rendu utilise des caractères ASCII pour rester lisible dans les terminaux Windows et Linux.

## Compilation et lancement

Sous Linux/macOS avec un compilateur C :

```sh
make
./snoopy
```

Le Makefile active `-std=c99 -Wall -Wextra -Wpedantic`. Pour lancer les tests non interactifs :

```sh
make test
```

Sous Windows, le projet peut être importé dans Code::Blocks en ajoutant tous les fichiers `.c` de `src/`, le dossier `include/` aux chemins d'inclusion et en sélectionnant C99. La couche `console.c` utilise `conio.h`/`windows.h` sous Windows et `termios` sous Linux/macOS. Lancer l'exécutable depuis la racine du projet afin que les chemins `levels/`, `saves/` et `data/` soient trouvés.

## Commandes

- Flèches ou `I/J/K/L` : déplacement case par case.
- `ESPACE` : casser le bloc cassable devant Snoopy.
- `P` : mettre en pause ou reprendre.
- `S` : sauvegarder la partie puis revenir au menu.
- Menu : touches `1` à `6`.

Le choix des flèches pour le déplacement réserve `S` à la sauvegarde, conformément au cahier des charges qui utilise également `S` dans l'exemple ZQSD.
Une partie commence avec 3 vies ; chaque niveau dure au plus 120 secondes. Les balles avancent toutes les 250 ms et les blocs temporaires changent d'état toutes les 3 secondes.

## Utiliser le menu

Lancer le jeu depuis la racine du projet, afin que les dossiers `levels/`, `saves/` et `data/` soient trouvés. Sous Linux/macOS, après compilation, le terminal peut être nettoyé avant le lancement avec :

```sh
clear && ./snoopy
```

Choisir ensuite une option avec la touche correspondante :

| Touche | Action |
|---|---|
| `1` | Commencer une nouvelle partie au niveau 1 |
| `2` | Charger une sauvegarde ; saisir son nom sans l’extension `.sav` |
| `3` | Lancer directement un niveau avec son mot de passe |
| `4` | Consulter les scores |
| `5` | Afficher les règles |
| `6` | Quitter le jeu |

Pour sauvegarder une partie en cours, appuyer sur `S`, puis saisir un nom composé de lettres, chiffres, `_` ou `-`. La partie est enregistrée dans `saves/<nom>.sav` et le jeu revient au menu. Choisir ensuite `2` pour la reprendre.

Les mots de passe des niveaux sont :

| Niveau | Mot de passe |
|---|---|
| 1 | `SNO1` |
| 2 | `SNO2` |
| 3 | `SNO3` |
| 4 | `SNO4` |

Après avoir terminé un niveau, le jeu affiche le mot de passe du niveau suivant.

## Organisation des modules

- `include/types.h` : identifiants des cases, structures et constantes du plateau.
- `src/console.c` : saisie sans Entrée, affichage, couleurs et horloge monotone avec implémentation par plateforme.
- `src/level.c` : lecture et validation des niveaux.
- `src/player.c`, `src/blocks.c`, `src/ball.c` : déplacements et règles des éléments.
- `src/timer.c`, `src/game.c` : temps, pause et boucle de jeu.
- `src/display.c`, `src/menu.c` : interface console.
- `src/save.c`, `src/password.c`, `src/score.c` : persistance et services de menu.

La matrice contient le terrain et les oiseaux. Snoopy et les balles sont stockés séparément pour éviter les états contradictoires lors de leurs déplacements. Les coordonnées sont `x = colonne`, `y = ligne`.

## Format des niveaux

Un fichier contient exactement 10 lignes de 20 chiffres, suivies éventuellement de directives :

| Chiffre | Élément |
|---|---|
| 0 | case vide |
| 1 | bloc cassable |
| 2 | bloc flèche |
| 3 | bloc piégé |
| 4 | bloc invincible |
| 5 | bloc temporaire |
| 6 | bloc poussable |
| 7 | position de départ (extraite au chargement) |
| 8 | balle (extraite au chargement) |
| 9 | oiseau |

Une balle peut être placée par une directive `B x y`, avec coordonnées à base zéro ; cette forme permet notamment de la placer sur une case contenant aussi un oiseau. Une directive de flèche suit la forme `F x y D`, avec coordonnées à base zéro et `D` égal à `U`, `D`, `L` ou `R`. Sans directive, le bloc flèche est orienté vers la droite. Le chargeur exige un Snoopy, une à deux balles, quatre oiseaux et un oiseau dans chacun des coins.

## Format des sauvegardes

Les fichiers `saves/<nom>.sav` sont du texte versionné (`SNOOPY_SAVE 1`). Ils contiennent le niveau, la position/direction de Snoopy, vies, score, temps, phase des blocs temporaires, matrice restante, orientations et directions déjà utilisées des blocs poussables, ainsi que les positions et directions des balles. Les noms de fichiers sont limités aux lettres, chiffres, `_` et `-`. Une sauvegarde invalide est refusée sans remplacer l'état courant.

Les scores sont enregistrés dans `data/scores.txt` au format `nom|score`, triés du plus élevé au plus faible.

## Niveaux et solutions indicatives

Les quatre coins restent accessibles par le bord du plateau ; le chemin proposé ci-dessous évite les obstacles centraux. Il faut ajuster le rythme pour éviter les trajectoires des balles.

1. **Niveau 1 — :** initiation, blocs invincibles et une balle. Depuis le départ, rejoindre le bord supérieur par une ligne libre, prendre les deux oiseaux du haut, longer le bord droit jusqu'en bas, puis le bord inférieur jusqu'au dernier oiseau.
2. **Niveau 2 —  :** introduction des blocs poussables. Le même trajet périphérique évite les blocs ; pour les tester, pousser un bloc vers une case vide puis ne pas tenter de le repousser dans la même direction.
3. **Niveau 3 — :** blocs cassables et pièges au centre. Rester sur la périphérie permet de récupérer les oiseaux sans casser de bloc ni toucher les pièges.
4. **Niveau 4 —  :** deux balles, flèches et blocs temporaires au centre. Le trajet périphérique évite ces blocs ; attendre une fenêtre sûre avant de traverser une case parcourue par une balle.

La difficulté croît par l'ajout des types de blocs et du nombre de balles ; les membres peuvent échanger leurs niveaux pour revue et test.

## Présentation et répartition Git conseillées

Chaque membre peut préparer une branche par module/niveau, puis proposer une pull request vers la branche d'intégration. Ordre suggéré : structures et console, niveaux 1–2, règles des blocs et niveaux 3–4, intégration/sauvegarde/tests. Dans la présentation : cahier des charges, modèle de données et modules, démonstration d'une partie et d'une sauvegarde, puis répartition et tests réalisés.

## Limites de cette version

Les blocs surprise et le niveau 5 optionnel ne sont pas inclus. Les scores sont ajoutés après la victoire complète. Les flèches de déplacement peuvent aussi être remplacées par `I/J/K/L` pour les terminaux sans pavé directionnel.
