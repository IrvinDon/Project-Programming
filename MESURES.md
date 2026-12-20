# Mesure du temps d'image - [Nkoulou Etoga Emmanuel Freddy]
Date : 20/12/2026

## Machine
tel(R) Core(TM) i5-4200M CPU @ 2.50GHz  / 256 GO SSD, 8GO RAM / Intel(R) HD Graphics 4600 (113 Mo) / Windows 11 / 60.00 Hz

## Conditions
Commit testé, Debug
2 objets (chasseur et proie seule la proie bouge)
durée du test: 3 minutes
joueur immobile: 16.90 ms
joueur en mouvement: 16.70 ms
max: 17.64 ms

Commit testé, release
2 objets (chasseur et proie, seule la proie bouge)
durée du test: 3 minutes
joueur immobile: 16.80 ms
joueur en mouvement: 16.70 ms
max: 17.48 ms

## Méthode
Les valeurs ont été relévées au bout de 20 essais ( 10 en debug et 10 en release)

## Résultats
| 20 essais | moyenne: 16.85 (ms) | 17.64 (ms) |

## Lecture
Ce qui peut fausser ces valeurs sont notament des actions comment changer de fenêtre lorsque le jeu est actif, ceci nous fait constater des pics de frame à 45 ou 30 par moments.