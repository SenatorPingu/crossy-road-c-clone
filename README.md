# Développement d'une application de jeu **Crossy Road** avec IA


## Objectif du projet

Ce projet doit vous permettre de mettre en œuvre des compétences en développement C, en implémentation de structures de données, en utilisation d'une librairie graphique externe, en intelligence artificielle et en gestion de projet, tout en étant un défi ludique et pratique avec la conception d'un jeu.

L'objectif de ce projet est de concevoir et de développer une application permettant de jouer au jeu électronique **Crossy Road**. 
L'application devra permettre à un joueur humain (dans un premier temps puis à une IA) de jouer une partie. 
Les élèves devront réaliser une application complète en langage C suivant deux réalisations :
- Une version intégralement textuelle avec une interaction avec le joueur par ligne de commande et
- Une version graphique utilisant la librairie libSDL (https://www.libsdl.org/)

![Crossy Road](crossy-road-revenue.webp)

## Cahier des charges

#### Fonctionnalités requises
   - **Réalisation d'une partie en mode textuel** : Permettre le lancement d'une partie en mode textuel dans un terminal et permettre à l'utilisateur d'y jouer.
   - **Réalisation d'une partie en mode graphique** : Permettre le lancement d'une partie en mode graphique et permettre à l'utilisateur d'y jouer.
   - **Réalisation d'un joueur virtuel** : Permettre le lancement d'une partie avec un joueur virtuel qui cherche à résoudre au mieux le jeu. L'affichage sera réalisé en mode textuel et graphique (choix laissé à l'utilisateur).


#### Technologies
   - **C** : Utilisation exclusive du langage C pour la programmation du jeu.
   - **libSDL** : Utilisation de la librairie C libSDL pour la réalisation de la version graphique de l'interface du jeu.
   - **OpenGL** : Utilisation  de OpenGL pour réaliser l'interface graphique en 3D du jeu.
   - **freetype** : Utilisation de freetype pour l'affichage d'écriture sur la partie, comme le score ou le nombre de pièces. 
   - **cglm** : Utilisation de la librairie cglm (OpenGL Mathematics for C), des fonctions mathématiques utiles à OpenGL.
   - **glad et KHR** : Utilisation des librairie glad et KHR qui permettent de configuer les fonctions OpenGL 4.1.
   - **Makefile** : Utilisation d'un makefile pour faciliter la compilation du projet.
   - **CI/CD Gitlab** : Utilisation d'une pipeline la réalisation automatique de tests.
   - **Goxel** : Utilisation de Goxel pour réaliser les assets 3D du jeu.
   - **Script bash** : Utilisation d'un script en bash pour autommatiser l'installation des dépendances utilisées.
   - **SQLITE3** : Utilisation d'une base de données SQL pour conserver les données relatives aux assets 3D, aux sons, et conserver les score pour les parties.