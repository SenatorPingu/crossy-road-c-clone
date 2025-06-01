#ifndef REGLES_H
#define REGLES_H

#include <stdbool.h>
#include "conventions.h"
#include "map.h"

/**
 * @brief Convertit une coordonnée locale (relative à un chunk) en coordonnée globale (relative à la map entière).
 * 
 * Cette fonction prend une coordonnée locale et la transforme en coordonnée globale en ajoutant
 * l'offset du chunk de la map. Utile pour convertir des positions relatives à un chunk en 
 * positions absolues dans la map.
 * 
 * @param co La coordonnée locale à convertir
 * @param gameMap Pointeur vers la map contenant l'offset_chunk nécessaire pour la conversion
 * @return coord La coordonnée globale correspondante
 */
coord get_global_coordinate(coord co, map *gameMap);

/**
 * @brief Convertit une coordonnée globale (relative à la map entière) en coordonnée locale (relative à un chunk).
 * 
 * Cette fonction prend une coordonnée globale et la transforme en coordonnée locale en soustrayant
 * l'offset du chunk de la map. Inverse de get_global_coordinate.
 * 
 * @param co La coordonnée globale à convertir
 * @param gameMap Pointeur vers la map contenant l'offset_chunk nécessaire pour la conversion
 * @return coord La coordonnée locale correspondante
 */
coord get_local_coordinate(coord co, map *gameMap);

/**
 * @brief Vérifie si une coordonnée donnée est valide et détermine son état.
 * 
 * Cette fonction analyse une position sur la map et détermine si elle est accessible,
 * mortelle, bloquée ou inconnue. Elle prend en compte le type de surface (route, rivière, 
 * pelouse, rails) et la présence d'objets mobiles ou fixes.
 * 
 * @param gameMap Pointeur vers la map du jeu contenant les chunks, surfaces et objets
 * @param co La coordonnée à vérifier
 * @param ticks Le nombre de ticks pour calculer la position future des objets mobiles
 * @return int État de la coordonnée : 
 *         - -1 (unknown) : type de surface inconnu
 *         - 0 (deadly) : position mortelle (eau sans rondin, collision avec véhicule/train)
 *         - 1 (pass) : position accessible
 *         - 2 (blocked) : position bloquée (arbre, obstacle fixe)
 */
int is_valid(map *gameMap, coord co, int ticks);

/**
 * @brief Vérifie si un mouvement dans une direction donnée est valide à partir d'une coordonnée donnée.
 * 
 * Cette fonction calcule la position de destination d'un mouvement et vérifie si ce mouvement
 * est possible, mortel ou bloqué. Elle gère également le cas spécial de l'attente.
 * 
 * @param gameMap Pointeur vers la map du jeu
 * @param current_pos La position actuelle du joueur
 * @param direction La direction du mouvement (NORD, SUD, EST, OUEST, ATTENDRE)
 * @param ticks Le nombre de ticks pour calculer la position future des objets
 * @return int Résultat du mouvement :
 *         - -1 : mouvement mortel
 *         - 0 : mouvement impossible/bloqué ou direction invalide
 *         - 1 : mouvement valide et sûr
 */
int is_valid_move(map *gameMap, coord current_pos, int direction, int ticks);

/**
 * @brief Convertit un tableau de directions en coordonnées correspondantes.
 * 
 * Cette fonction simule une séquence de mouvements à partir d'une position de départ
 * et retourne le chemin complet sous forme de coordonnées. Elle prend en compte
 * le déplacement automatique sur les rondins dans les rivières.
 * 
 * @param gameMap Pointeur vers la map du jeu pour les calculs de déplacement
 * @param start Pointeur vers la coordonnée de départ
 * @param directions Tableau des directions à suivre (NORD, SUD, EST, OUEST, ATTENDRE)
 * @param len Nombre de directions dans le tableau
 * @return coord* Tableau des coordonnées correspondant au chemin, ou NULL en cas d'erreur.
 *                Le tableau doit être libéré avec free() après utilisation.
 */
coord *directions_to_coords(map *gameMap, coord* start, int *directions, int len);

/**
 * @brief Calcule le score espéré pour un chemin donné.
 * 
 * Cette fonction évalue la qualité d'un chemin en calculant le score potentiel
 * basé sur la progression vers le haut (score de distance) et la collecte de powerups.
 * 
 * @param gameMap Pointeur vers la map contenant le score actuel et les powerups
 * @param co Tableau des coordonnées représentant le chemin à évaluer
 * @param len Nombre de coordonnées dans le chemin
 * @return int Le score total espéré pour ce chemin (score actuel + progression + powerups)
 */
int score(map *gameMap, coord *co, int len);

/**
 * @brief Déplace le joueur selon la direction et met à jour la map.
 * 
 * Cette fonction principale gère le mouvement du joueur en temps réel. Elle vérifie
 * la validité du mouvement, gère les collisions, met à jour la position du joueur,
 * fait défiler la map si nécessaire, et gère la collecte des powerups.
 * 
 * @param gameMap Pointeur vers la map du jeu (sera modifiée)
 * @param direction La direction du mouvement (NORD, SUD, EST, OUEST, ATTENDRE)
 * @param rollLink Pointeur vers un entier qui sera mis à 1 si la map a défilé, 0 sinon
 * @param coinCollected Pointeur vers un entier qui sera mis à 1 si une pièce a été collectée, 0 sinon
 * @return int Résultat de l'action :
 *         - -1 : mort du joueur
 *         - 0 : mouvement impossible
 *         - 1 : mouvement réussi
 *         - 2 : mouvement trop rapide (limitation de vitesse)
 */
int play(map *gameMap, int direction, int *rollLink, int *coinCollected);

/**
 * @brief Corrige et ajuste la position du joueur selon les règles du jeu.
 * 
 * Cette fonction ajuste automatiquement la position du joueur selon le contexte :
 * - Arrondit les coordonnées sur les surfaces terrestres
 * - Aimante le joueur sur les rondins dans les rivières (positions 0.5, 1.5, 2.5)
 * 
 * @param co La coordonnée à corriger
 * @param gameMap Pointeur vers la map pour déterminer le type de surface et les objets
 * @return coord La coordonnée corrigée selon les règles du jeu
 */
coord correct_position(coord co, map *gameMap);

#endif // REGLES_H
