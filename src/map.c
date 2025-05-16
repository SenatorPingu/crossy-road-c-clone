#include "map.h"

//flag pour l'initialisation unique de l'aléatoire
bool random_initialized = false;

//fonction pour initialiser la seed une seule fois dans tout le programme
void init_seed(){
    if(!random_initialized){
        srand(time(NULL));
        random_initialized = true;
    }
}

chunk* chunk_start(bool first){
    //allocation des objets
    data *objects = malloc(sizeof(data));
    data *powerups = malloc(sizeof(data));
    chunk *c = malloc(sizeof(chunk));


    //si c'est la première ligne, elle est remplie d'arbres
    if(first){
        objects->size = WIDTH;
        float current_pos = 0;
        for(int i=0; i<objects->size; i++){
            objects->types[i] = 32;
            objects->positions[i] = current_pos++;
        }
    }
    //sinon elle a un arbre sur les côtés
    else{
        objects->size = 2;
        objects->types[0] = 32;
        objects->types[1] = 32;
        objects->positions[0] = 9;
        objects->positions[1] = 18;
    }

    //on initialise les powerups
    powerups->size = 0;

    c->objects = objects;
    c->powerups = powerups;
    c->velocity = 0;
    return c;
}

//place les items selon qu'ils sont des obstacles ou des powerups, suivant surface
void place_items(int* obstacles, int* powerups,int surface, int score){
    //initialisation de la seed
    init_seed();

    //ouverture de la connexion à la db
    sqlite3* db = ouvrir_connection(DB_NAME);

    //on place des obstacles (voiture, arbre, )
    if(surface != RAILS){
        for(int i=0; i<WIDTH; i++){
            int place = rand()%100;
            if(place<PROBA_OBSTACLES && i != FORBIDDEN_INDEX){
                if(surface == LAWN){
                    obstacles[i] = get_obstacle(db); 
                }
                if(surface == ROAD){
                    obstacles[i] = get_vehicle(db);
                }
                if(surface == RIVER){
                    obstacles[i] = get_trunk(db,score);
                }
            }
        }
    }else{ //on place des powerups
        for(int i=0; i<WIDTH; i++){
            int place = rand()%100;
            if(place<PROBA_POWERUP){
                if(surface == LAWN){
                    if(obstacles[i] == 0){
                        powerups[i] = 1;
                    }
                }else{
                    powerups[i] = 1; //à remplacer par un rand()%<nombre d'objets> 
                }
            }
        }
    }

    //fermeture de la connexion
    fermer_connection(db);
}

//génère un chunk suivant une surface 
chunk* generate_chunk(int surface, int score){
    //on alloue la mémoire pour les composantes du chunk
    int* objects = calloc(WIDTH,sizeof(int));
    int* powerups = calloc(WIDTH,sizeof(int));

    //on alloue la mémoire pour le chunk
    chunk* c = malloc(sizeof(chunk));

    //placement des items
    place_items(objects,powerups,surface,score);

    //initialisation aléatoire
    init_seed();
    //direction aléatoire de déplacement (vitesse négative ou positive)
    int sign = (rand()%2 == 0) ? -1 : 1;
    //vitesse aléatoire entre 0 et 9
    
    int velocity;
    if(surface == RAILS){
        velocity = 9;
    }else if(surface == RIVER){
        //vitesse max plus faible si c'est une rivière
        velocity = sign*rand()%3;
    }else if(surface== LAWN){
        velocity = 0;
    }else{
        velocity = sign*rand()%MAX_VELOCITY;
    }
    //ajout dans le chunk
    c->objects = objects;
    c->powerups = powerups;
    c->velocity = velocity;
    return c;
}

//initialise les chunks
chunk** init_chunks(int *surfaces){
    //on alloue le bon nombre de chunks
    chunk** chunks = malloc(LENGTH*sizeof(chunk*));
    
    //ligne d'arbre qui empêche d'aller en arrière au départ
    chunks[0] = chunk_start(true);
    //zone déboisée pour le départ
    for(int i=1; i<7; i++){
        chunks[i] = chunk_start(false);
    }
    for(int i=7; i<LENGTH; i++){
        //on génère chaque chunk
        chunks[i] = generate_chunk(surfaces[i],0); 
    }
    return chunks;
}

//initialise les surfaces
int* init_surfaces(){
    //initialisation de la seed
    init_seed();
    //allocation de la mémoire
    int* surfaces = malloc(LENGTH*sizeof(int));

    //la zone de départ est constituée d'herbe
    for(int i=0; i<7; i++){
        surfaces[i] = LAWN;
    }

    for(int i=7; i<LENGTH; i++){
        //chaque ligne est une surface aléatoire parmi les 4 possibles, affinage possible
        surfaces[i] = rand()%4;
    }
    return surfaces;
}

//initialise la map
map* init_map(){
    //initialisation des composantes grâce aux fonctions auxiliaires 
    int* surfaces = init_surfaces();
    chunk** chunks = init_chunks(surfaces);
    
    //allocation mémoire de la map
    map* m = malloc(sizeof(map));
    
    //ajout des valeurs
    m->chunks = chunks;
    m->player = START;  //constante définie dans map.h
    m->surfaces = surfaces;
    m->offset_chunk = 0;
    m->score = 0;

    return m;
}

//effectue un roulement de chunk sur la map
void one_roll(map* m, int score) {
    //génération d'une nouvelle surface
    int new_surface = rand()%4;
    //roulement des surfaces
    for(int i=0; i<LENGTH-1; i++){
        m->surfaces[i] = m->surfaces[i+1];
    }
    m->surfaces[LENGTH-1] = new_surface;

    //génération du nouveau chunk
    chunk* c = generate_chunk(new_surface,score);

    //roulement des chunks
    free_chunk(m->chunks[0]);
    for (int i = 0; i < LENGTH - 1; i++)
    {
        m->chunks[i] = m->chunks[i + 1];
    }
    m->chunks[LENGTH - 1] = c;
    m->offset_chunk = m->offset_chunk + 1;
}

//fonction auxiliaire pour afficher un tableau d'int (int*)
void print_array(int* arr, int len){
    printf("[");
    for(int i=0; i<len-1; i++){
        printf("%d,",arr[i]);
    }
    printf("%d]\n",arr[len-1]);
}

//fonction valeur absolue
int abs(int x){
    if(x>=0){
        return x;
    }
    return -x;
}

void rotate_left(int* arr, int len, int n) {
    if (len <= 1) return;

    if (n == 0) return;

    int* temp = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) temp[i] = arr[i];
    for (int i = 0; i < len - n; i++) arr[i] = arr[i + n];
    for (int i = 0; i < n; i++) arr[len - n + i] = temp[i];
    free(temp);
}

void rotate_right(int* arr, int len, int n) {
    if (len <= 1) return;

    if (n == 0) return;

    int* temp = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) temp[i] = arr[len - n + i];
    for (int i = len - 1; i >= n; i--) arr[i] = arr[i - n];
    for (int i = 0; i < n; i++) arr[i] = temp[i];

    free(temp);
}

//déplace les objets sur un chunk
void move_objects_chunk(chunk *c, int surface, int score){
    //initialisation aléatoire
    init_seed();

    //ouverture connexion db
    sqlite3 *db = ouvrir_connection(DB_NAME);

    int v = c->velocity;
    //deplacement vers la droite
    if(v>0){
        rotate_right(c->objects,WIDTH,v);
        //si on est sur une rivière les powerups se déplacent aussi
        if(surface == RIVER){
            rotate_right(c->powerups,WIDTH,v);
        }
    }
    //deplacement vers la gauche
    else{
        rotate_left(c->objects,WIDTH,abs(v));

        //si on est sur une rivière les powerups se déplacent aussi
        if(surface == RIVER){
            rotate_left(c->powerups,WIDTH,abs(v));
        }
    }

    //fermture connexion db
    fermer_connection(db);
    
}

//déplace les objets 
void move_objects(map *m, int score){
    //on bouge les objets de chaque chunk
    for(int i=0; i<LENGTH; i++){
        move_objects_chunk(m->chunks[i],m->surfaces[i],score);
    }
}

//affiche un chunk
void print_chunk(chunk* c){
    printf("objects  : ");
    print_array(c->objects,WIDTH);
    printf("powerups : ");
    print_array(c->powerups,WIDTH);
    printf("velocity : %d\n", c->velocity);
}

//affiche la map
void print_map(map* m){
    printf("surfaces : ");
    print_array(m->surfaces,LENGTH);
    printf("player : {%d,%d}\n",m->player.x,m->player.y);
    printf("chunks : \n");
    for(int i=0; i<LENGTH; i++){
        print_chunk(m->chunks[i]);
    }
}


//libère un chunk
void free_chunk(chunk* c){
    
    //on libère les obstacles
    free(c->objects->positions);
    free(c->objects->types);
    free(c->objects);
    
    //on libère les powerups
    free(c->powerups->positions);
    free(c->powerups->types);
    free(c->powerups);

    //et on libère le chunk
    free(c);
}

//libère la map
void free_map(map* m){

    //on parcourt les chunks pour les libérer un à un
    for(int i=0; i<LENGTH; i++){
        free_chunk(m->chunks[i]);
    }

    //libération des chunks
    free(m->chunks);

    //on libère les surfaces et enfin la map
    free(m->surfaces);
    free(m);
}
