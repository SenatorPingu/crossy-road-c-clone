#ifndef MAP_H
#define MAP_H

#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "conventions.h"
#include "data_base.h"


/**
 * @brief Structure contenant les objets ou power-ups d'une ligne.
 * 
 * Chaque objet a une position flottante, un type, et le nombre total est stocké.
 */
typedef struct data {
    float* positions;  ///< Positions des objets sur la ligne.
    int* types;        ///< Types d’objets (véhicule, tronc, pièce, etc.).
    int size;          ///< Nombre total d’objets/power-ups.
} data;

/**
 * @brief Représente une ligne (chunk) de la map.
 * 
 * Contient les objets en mouvement, les power-ups indépendants, et une vitesse globale.
 */
typedef struct chunk {
    data* objects;     ///< Objets en mouvement (troncs, voitures…).
    data* powerups;    ///< Power-ups et pièces placés sur la ligne.
    int velocity;      ///< Vitesse de déplacement des objets.
} chunk;

/**
 * @brief Structure globale représentant l’état complet de la map.
 * 
 * Contient les surfaces, les chunks visibles, la position du joueur, l’offset de scrolling et le score.
 */
typedef struct map {
    int* surfaces;     ///< Types de surfaces des lignes (route, rivière…).
    chunk** chunks;    ///< Tableau de pointeurs vers les chunks visibles.
    coord player;      ///< Coordonnées du joueur.
    int offset_chunk;  ///< Offset vertical utilisé pour le scroll.
    int score;         ///< Score actuel du joueur.
    int argent;       ///< Nombre de pièces collectées par le joueur.
} map;

/**
 * @brief Donne le temps actuel en secondes depuis le début du programme.
 * 
 * Utilise clock_gettime avec CLOCK_MONOTONIC pour une mesure fiable.
 * 
 * @return Temps actuel en secondes (valeur flottante).
 */
float get_time(void);

/**
 * @brief Calcule un facteur de vitesse en fonction du score.
 *
 * Renvoie la valeur de la vitesse en fonction du score et du type de surface
 *
 * @param score Le score actuel du joueur.
 * @return vitesse en entier compris entre 0 et MAX_VELOCIY, TRAIN_VELOCITY pour le train .
 */
int velocity(int score, int surface);

/**
 * @brief Place aléatoirement les objets et power-ups dans un chunk.
 * 
 * La génération dépend du type de surface et du score (pour la difficulté).
 * 
 * @param[out] c       Chunk à remplir.
 * @param[in]  surface Type de surface concernée.
 * @param[in]  score   Score du joueur.
 */
void place_items(chunk* c, int surface, int score);

/**
 * @brief Génère un chunk aléatoire selon la surface et le score.
 * 
 * @param[in] surface  Type de surface.
 * @param[in] score    Score actuel du joueur.
 * @return Pointeur vers un chunk nouvellement alloué.
 */
chunk* generate_chunk(int surface, int score);

/**
 * @brief Initialise les chunks de départ de la map.
 * 
 * @param[in] surface  Tableau des types de surfaces.
 * @return Tableau de chunks initialisé.
 */
chunk** init_chunks(int* surface);

/**
 * @brief Initialise les types de surfaces utilisés dans la map.
 * 
 * @return Tableau de surfaces (type par ligne).
 */
int* init_surfaces(void);

/**
 * @brief Initialise l’ensemble de la map (surfaces, chunks, joueur…).
 * 
 * @return Pointeur vers la structure map prête à l’emploi.
 */
map* init_map(void);

/**
 * @brief Fait défiler la map d’un cran et génère un nouveau chunk.
 * 
 * Appelé à chaque "avancement" du joueur ou boucle de jeu.
 * 
 * @param[in,out] m     Map à modifier.
 * @param[in]     score Score actuel pour ajuster la difficulté.
 */
void one_roll(map* m, int score);

/**
 * @brief Déplace les objets d’un chunk en fonction de leur vitesse.
 * 
 * @param[in,out] c              Chunk à mettre à jour.
 * @param[in]     surface        Surface du chunk.
 * @param[in]     previous_frame Temps écoulé depuis la dernière frame (en secondes).
 * @param[in,out] player         Pointeur vers les coordonnées du joueurs, modifiées s'il est sur un tronc   
 * @param[in]     y_chunk        Index du chunk dans la map.
 * @return  Flag pour savoir si une alarme doit être déclenchée
 */
bool move_objects_chunk(chunk* c, int surface, float previous_frame, coord *player, int y_chunk);

/**
 * @brief Déplace les objets de toute la map (véhicules, troncs…).
 * @param[in,out] m              Map à mettre à jour.
 * @param[in]     previous_frame Temps écoulé depuis la dernière frame.
 * @return                       Tableau de bool qui donne les lignes sur 
 * lesquels une alarme se déclenche à la prochaine frame
 */
bool* move_objects(map* m, float previous_frame);

/**
 * @brief Libère la mémoire allouée à un chunk.
 * @param[in,out] c Chunk à désallouer.
 */
void free_chunk(chunk* c);

/**
 * @brief Libère toute la mémoire allouée à la map.
 * 
 * @param[in,out] m Map à désallouer.
 */
void free_map(map* m);

/**
 * @brief Génère un chunk spécifique à la zone de départ.
 * 
 * @param[in] first Booléen pour savoir si c’est le tout premier chunk.
 * @return Chunk de départ généré.
 */
chunk* chunk_start(bool first);

#endif // MAP_H
