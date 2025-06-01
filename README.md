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
   - **OpenGL** : Utilisation d'OpenGL pour réaliser l'interface graphique en 3D du jeu.
   - **freetype** : Utilisation de freetype pour l'affichage d'écriture dans le jeu, comme le score ou le nombre de pièces. 
   - **cglm** : Utilisation de la librairie cglm (OpenGL Mathematics for C), des fonctions mathématiques utiles à OpenGL.
   - **glad et KHR** : Utilisation des librairies glad et KHR qui permettent de configurer les fonctions OpenGL 4.1.
   - **Makefile** : Utilisation d'un makefile pour faciliter la compilation du projet.
   - **CI/CD Gitlab** : Utilisation d'une pipeline pour la réalisation automatique de tests.
   - **Goxel** : Utilisation de Goxel pour réaliser les assets 3D du jeu.
   - **Script bash** : Utilisation d'un script en bash pour automatiser l'installation des dépendances utilisées.
   - **SQLITE3** : Utilisation d'une base de données SQL pour conserver les données relatives aux assets 3D, aux sons, et conserver les scores des parties.

## Utilisation du projet

#### Installation du projet

   - Clonez ce dépôt dans votre répertoire personnel et placez-vous à la racine du projet : 
```bash
# En HTTPS
git clone https://gibson.telecomnancy.univ-lorraine.fr/projets/2425/ppii-s6/ppii-s6-grp-11.git
cd ppii-s6/ppii-s6-grp-11
```   
```bash
# En SSH
git clone git@gibson.telecomnancy.univ-lorraine.fr:projets/2425/ppii-s6/ppii-s6-grp-11.git
cd ppii-s6/ppii-s6-grp-11
```  
   - Lancez le script d'installation (install_dependencies.sh) qui se trouve dans utils.
```bash
# En se plaçant à la racine
./utils/install_dependencies.sh
```
 Celui-ci permet d'installer une partie des dépendances sur les machines MacOS et les Linux basés sur Debian. Le reste des dépendances se trouve directement dans le dossier include.

#### Lancement du projet et jeu
   - Exécutez la commande suivante à la racine du projet : 
   ```bash
   make run
   ```
   - Appuyez sur la touche [espace] pour lancer le jeu une fois démarré.
   - Utilisez les touches Z,Q,S et D pour vous déplacer.
   - Utilisez la touche C afin de changer de vue (3 disponibles).
   - Utilisez la touche I pour activer l'IA.
   - Une fois l'IA activée, utilisez la touche V pour visualiser le calcul des chemins (surtout utile pour le debug).
   - Une fois la partie finie, utilisez la touche R pour relancer une partie.
   - Utilisez la touche M pour couper/activer le son général. (A n'importe quel moment, mais l'indication visuelle n'est active qu'en jeu et non sur le menu).
   - Utilisez la touche X pour quitter la partie à n'importe quel moment.
