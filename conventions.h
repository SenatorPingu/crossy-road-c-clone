//la longueur de la map
#ifndef LENGTH
#define LENGTH 30
#endif

//la largeur de la map
#ifndef WIDTH
#define WIDTH 27
#endif

//probabilité d'apparition d'un obstacle
#ifndef PROBA_OBSTACLES
#define PROBA_OBSTACLES 33
#endif

//probabilité d'apparition d'un power-up
#ifndef PROBA_POWERUP
#define PROBA_POWERUP 5
#endif

//Nombre d'obstacles max
#ifndef MAX_OBSTACLES 
#define MAX_OBSTACLES 8
#endif

//case centrale à laisser libre quoiqu'il arrive 
#ifndef FORBIDDEN_INDEX
#define FORBIDDEN_INDEX 4
#endif

//vitesse maximale possible
#ifndef MAX_VELOCITY
#define MAX_VELOCITY 10
#endif

//une constante qui dit qu'on est en présence de pelouse
#ifndef LAWN
#define LAWN 0
#endif

//une constante qui dit qu'on est en présence de route
#ifndef ROAD
#define ROAD 1
#endif

//une constante qui dit qu'on est en présence d'un fleuve
#ifndef RIVER
#define RIVER 2
#endif

//une constante qui dit qu'on est en présence de rails 
#ifndef RAILS
#define RAILS 3
#endif

//position de départ du joueur
#ifndef START
#define START ((coord){7,4})
#endif

//utilisé pour maintenir les coordonnées du joueur 
typedef struct coord
{
    int x,y;
}coord;
