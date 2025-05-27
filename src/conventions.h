#ifndef CONVENTIONS_H
#define CONVENTIONS_H

//position de départ max du train
#define TRAIN_OFFSET 300

//position de détection pour l'alarme
#define TRIGGER 65 // Attention je modifie pour tester

//la longueur de la map
#define LENGTH 30

//la largeur de la map
#define WIDTH 27

// largeur exploitable
#define WIDTH_EXPLOITABLE 9

//probabilité d'apparition d'un obstacle
#define PROBA_OBSTACLES 15

//probabilité d'apparition d'un power-up
#define PROBA_POWERUP 5

//Nombre d'obstacles max
#define MAX_OBSTACLES 8

//case centrale à laisser libre quoiqu'il arrive 
#define FORBIDDEN_INDEX 13

//vitesse du train
#define TRAIN_VELOCITY 40

//vitesse des troncs
#define MAX_LOGS_VELOCITY 4

//vitesse max possible
#define MAX_VEHICLES_VELOCITY 3

//score nécessaire pour atteindre la vitesse max
#define SCORE_MAX_VELOCITY 250

//nombre de pièces max par lignes 
#define MAX_COIN_PER_CHUNK 1

//une constante qui dit qu'on est en présence de pelouse
#define LAWN 0

//une constante qui dit qu'on est en présence de route
#define ROAD 1

//une constante qui dit qu'on est en présence d'un fleuve
#define RIVER 2

//une constante qui dit qu'on est en présence de rails 
#define RAILS 3

// TICKS en seconde
#define TICKS 0.1

//position de départ du joueur : centré en bas de la map
#define START ((coord){roundf(WIDTH / 2), 4})
//objectif de l'IA : centré en haut de la map
#define GOAL ((coord){roundf(WIDTH / 2), LENGTH - 1})

//utilisé pour maintenir les coordonnées du joueur 
typedef struct coord
{
    float x,y;
}coord;
// indique la direction
#define ATTENDRE -1
#define NORD 0
#define EST 1
#define SUD 2
#define OUEST 3


#endif //CONVENTIONS_H