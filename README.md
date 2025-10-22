
# Projet : Simulation d'Interception 2D

## 1\. Objectif du Projet 

Ce projet simule l'interception d'une cible mobile par un missile guidé dans un environnement 2D.

L'objectif est de modéliser et de valider la loi de guidage par **Navigation Proportionnelle (PN)**, la méthode de guidage la plus utilisée dans les systèmes d'armes réels.

## 2\. Technologies Utilisées

  * **Moteur de Simulation :** `C` (langage C)
      * Le C est utilisé pour sa performance. Il gère la boucle de simulation, résout la cinématique (positions, vitesses) et implémente la logique de guidage en temps discret.
  * **Visualisation des Données :** `MATLAB`
      * MATLAB est utilisé pour lire les données de trajectoire générées par le programme C et les afficher graphiquement.

## 3\. Principe de Fonctionnement 

La simulation se déroule en deux temps :

1.  **Calcul (en C) :**

      * Le programme `pn_simulation.c` est compilé.
      * À l'exécution, il simule, pas à pas (`DT`), le mouvement de la cible et du missile.
      * À chaque pas, le missile calcule la **vitesse de rotation de sa ligne de visée** ($\dot{\lambda}$) vers la cible.
      * Il applique ensuite la loi de Navigation Proportionnelle ($a_c = N \cdot V_c \cdot \dot{\lambda}$) pour commander une accélération latérale, forçant $\dot{\lambda}$ à devenir nul.
      * Toutes les positions sont enregistrées dans le fichier `trajectory.csv`.

2.  **Visualisation (en MATLAB) :**

      * Le script `plot_trajectory.m` lit le fichier `trajectory.csv`.
      * Il trace les trajectoires de la cible (en rouge) et du missile (en bleu) sur un graphique 2D pour valider visuellement l'interception.

## 4\. Comment l'Utiliser

**Prérequis :**

  * Un compilateur C (comme `gcc`)
  * MATLAB

**Étapes :**

1.  Ouvrir un terminal et compiler le programme C :
    ```bash
    gcc -o simulation pn_simulation.c -lm
    ```
2.  Exécuter la simulation pour générer les données :
    ```bash
    ./simulation
    ```
3.  Ouvrir MATLAB, exécuter le script `plot_trajectory.m` pour voir le résultat.