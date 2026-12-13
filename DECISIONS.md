-- Semaine 1 — Séparation entre code et écran.

* **Problème :** Comment structurer le projet avec Jenga pour garantir que les règles du jeu (déplacements, souffle, contamination) fonctionnent indépendamment de l'interface graphique (NKWindow ou NKCanvas)
* **Option A :** Coder toute la simulation directement dans les méthodes de mise à jour de `NkCanvasGuiApp` dans le module `ecran/`.
* **Option B :** Isoler toute la logique métier dans une bibliothèque statique (`regles/`) sans aucune dépendance au kit Canvas, et créer un exécutable console dédié (`tests/`) lié à cette bibliothèque.
* **Choix :** **Option B** (Architecture découplée `regles/` en `staticlib` + `tests/` en `consoleapp`).
* **Raison :** Le cadre du projet impose de prouver la séparation logique/écran via un test console sans fenêtre. Cela permet de rejouer des scénarios déterministes (comme le test en 10 étapes) et d'isoler les bugs de gameplay des problèmes d'affichage.
-- Semaine 2 — Mise en place du « L'aire de jeu rétrécit »

* **Problème :** Comment appliquer la contrainte tirée au sort (*« l'aire de jeu rétrécit »*) dans une cour d'école vue de dessus sans bloquer les déplacements ni casser les règles de contournement d'obstacles des chasseurs ?
* **Option A :** Faire disparaître aléatoirement des zones ou des obstacles de la cour au fil du temps.
* **Option B :** Définir une zone sûre rectangulaire ou circulaire centrée sur la cour dont le rayon/les bordures se réduisent progressivement à intervalle régulier jusqu'à la sonnerie de la cloche, repoussant ou pénalisant les élèves restés à l'extérieur.
* **Choix :** **Option B** ??.
* **Raison :**