#include "map.h"

// flag pour l'initialisation unique de l'aléatoire
bool random_initialized = false;

//la seed est en variable globale, elle est modifiée par init_seed, pour conserver la seed 
unsigned int seed;

// Renvoie le temps écoulé en secondes depuis un point arbitraire (boot ou autre).
float get_time(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts); // Temps monotone = ne recule jamais
    return (float)ts.tv_sec + (float)ts.tv_nsec / 1e9f;
}

 

// fonction pour initialiser la seed une seule fois dans tout le programme
void init_seed(void)
{
    if (!random_initialized)
    {
        seed = time(NULL);
        srand(seed);
        random_initialized = true;
    }
}

int velocity(int score, int surface){
    init_seed();
    switch(surface){
        case LAWN:
            return 0;
            break;
        case RAILS:
            return TRAIN_VELOCITY;
            break;
        case ROAD:
            return (score/SCORE_MAX_VELOCITY)*MAX_VEHICLES_VELOCITY+ rand()%2+2;
            break;
        case RIVER:
            return rand()%LOGS_VELOCITY + score/SCORE_MAX_VELOCITY;
            break;
    }
    return -1; //cas jamais atteint
}

chunk *chunk_start(bool first)
{
    // allocation des données
    data *objects = malloc(sizeof(data));
    data *powerups = malloc(sizeof(data));
    chunk *c = malloc(sizeof(chunk));

    // si c'est la première ligne, elle est remplie d'arbres
    if (first)
    {
        // allocation de la mémoire des objets
        objects->size = WIDTH;
        objects->positions = malloc(objects->size * (sizeof(float)));
        objects->types = malloc(objects->size * sizeof(int));
        float current_pos = 0;
        for (int i = 0; i < objects->size; i++)
        {
            objects->types[i] = 33;
            objects->positions[i] = current_pos++;
        }
    }
    // sinon elle a un arbre sur les côtés
    else
    {
        objects->size = WIDTH;
        objects->positions = malloc(objects->size * sizeof(float));
        objects->types = malloc(objects->size * sizeof(int));
        // Place trees at the sides, rest is empty
        for (int i = 0; i < objects->size; i++)
        {
            objects->types[i] = -1;
            objects->positions[i] = 0;
        }
        objects->types[0] = 33;
        objects->types[WIDTH - 1] = 33;
        objects->positions[0] = 9;
        objects->positions[WIDTH - 1] = 17;
    }

    // on initialise les powerups
    powerups->size = 0;
    powerups->positions = malloc(sizeof(float));
    powerups->positions[0] = -200.0;
    powerups->types = malloc(sizeof(int));
    powerups->types[0] = -1;

    c->objects = objects;
    c->powerups = powerups;
    c->velocity = 0;
    return c;
}

void place_items(chunk *c, int surface, int score)
{
    init_seed();
    sqlite3 *db = ouvrir_connection(DB_NAME);

    // Détermination du nombre d'objets selon la surface
    switch (surface)
    {
    case RAILS:
        c->objects->size = 1;
        break;
    case LAWN:
        c->objects->size = rand() % (WIDTH - 1) + 1; // on s'assure qu'on a jamais 0 objet par ligne pour éviter les bugs
        break;
    case RIVER:
        c->objects->size = (c->velocity == 0) ? rand() % (WIDTH - 10) + 1 : rand() % (WIDTH / LEN_LOGL3 - 5) + 5;
        break;
    case ROAD:
        c->objects->size = rand() % (WIDTH / LEN_TRUCK - 5) + 1;
        break;
    }

    // allocation des positions et des types d'objets
    c->objects->positions = malloc(c->objects->size * sizeof(float));
    c->objects->types = malloc(c->objects->size * sizeof(int));

    // nombre d'objets placés
    int placed = 0;
    // nombre d'essais restants
    int tries = 0;

    // Initialisation du placement
    bool occupied[WIDTH] = {false};
    // on bloque la colonne du milieu pour la laisser libre sur l'herbe
    if (surface == LAWN)
        occupied[FORBIDDEN_INDEX] = true;

    // cas particulier pour les nénuphars, on en pose un obligatoirement au milieu
    if (surface == RIVER && c->velocity == 0)
    {
        occupied[FORBIDDEN_INDEX] = true;
        c->objects->positions[placed] = (float)FORBIDDEN_INDEX;
        c->objects->types[placed] = get_nenuphar(db);
        placed++;
    }

    // placement des objets
    while (placed < c->objects->size && tries < 1000)
    {
        int id = -1;

        // Choix du type d’objet selon la surface
        switch (surface)
        {
        case RAILS:
            id = get_train(db);
            break;
        case LAWN:
            id = get_obstacle(db);
            break;
        case RIVER:
            id = (c->velocity == 0) ? get_nenuphar(db) : get_trunk(db, score);
            break;
        case ROAD:
            id = get_vehicle(db);
            break;
        }

        // on place le train plus loin que les autres objets
        if (surface == RAILS)
        {
            float spawn_range = WIDTH + 2 * TRAIN_OFFSET;
            float train_pos = ((float)rand() / RAND_MAX) * spawn_range - TRAIN_OFFSET;
            c->objects->positions[0] = train_pos;
            c->objects->types[0] = id;
            placed++;
            tries++;
        }
        else
        {
            int len = len_movable(id);
            int pos = rand() % (WIDTH - len + 1); // position entière
            bool can_place = true;

            // Vérifie s'il y a chevauchement
            for (int j = pos; j < pos + len; j++)
            {
                if (occupied[j])
                {
                    can_place = false;
                    break;
                }
            }

            // Si possible, on place
            if (can_place)
            {
                for (int j = pos; j < pos + len; j++)
                {
                    occupied[j] = true;
                }

                c->objects->positions[placed] = (float)pos; // cast en float ici
                c->objects->types[placed] = id;
                placed++;
            }

            tries++;
        }
    }

    // Détermination du nombre de powerups dans la ligne et allocations restantes
    c->powerups->size = rand() % MAX_COIN_PER_CHUNK + 1;
    c->powerups->positions = malloc(c->powerups->size * sizeof(float));
    c->powerups->types = malloc(c->powerups->size * sizeof(int));

    // Placement des powerups (coins)
    int coins_placed = 0;
    tries = 0;

    while (coins_placed < c->powerups->size && tries < 1000)
    {
        int pos = rand() % WIDTH; // entre 9 inclus et 18 exclu

        bool can_place = true;

        switch (surface)
        {
        case RIVER:
        {
            // Vérifie qu’il y a un tronc ou un nénuphar à cet endroit
            can_place = false;
            for (int i = 0; i < c->objects->size; i++)
            {
                int obj_pos = (int)c->objects->positions[i];
                int len = len_movable(c->objects->types[i]);
                if (pos >= obj_pos && pos < obj_pos + len)
                {
                    can_place = true;
                    break;
                }
            }
            break;
        }

        case LAWN:
        {
            // Vérifie qu’il n’y a PAS d’objet à cet endroit
            for (int i = 0; i < c->objects->size; i++)
            {
                if ((int)c->objects->positions[i] == pos)
                {
                    can_place = false;
                    break;
                }
            }
            break;
        }

        case ROAD:
        case RAILS:
            // Rien à vérifier, on peut poser librement
            can_place = true;
            break;
        }

        if (can_place)
        {
            c->powerups->positions[coins_placed] = (float)pos;
            c->powerups->types[coins_placed] = get_piece(db);
            coins_placed++;
        }

        tries++;
    }

    // fermeture de la connxion à la db
    fermer_connection(db);
}

// génère un chunk suivant une surface
chunk *generate_chunk(int surface, int score)
{
    // on alloue la mémoire pour les composantes du chunk
    data *objects = malloc(sizeof(data));
    data *powerups = malloc(sizeof(data));

    // on alloue la mémoire pour le chunk
    chunk *c = malloc(sizeof(chunk));
    c->objects = objects;
    c->powerups = powerups;

    // initialisation aléatoire
    init_seed();

    // direction aléatoire de déplacement (vitesse négative ou positive)
    int sign = (rand() % 2 == 0) ? -1 : 1;

    //on assigne la vitesse au chunk avec une fonction adaptée
    c->velocity = sign*velocity(score,surface);

    // placement des items
    place_items(c, surface, score);
    return c;
}

// initialise les chunks
chunk **init_chunks(int *surfaces)
{
    // on alloue le bon nombre de chunks
    chunk **chunks = malloc(LENGTH * sizeof(chunk *));

    // ligne d'arbre qui empêche d'aller en arrière au départ
    chunks[0] = chunk_start(true);
    // zone déboisée pour le départ
    for (int i = 1; i < 7; i++)
    {
        chunks[i] = chunk_start(false);
    }
    for (int i = 7; i < LENGTH; i++)
    {
        // on génère chaque chunk
        chunks[i] = generate_chunk(surfaces[i], 0);
    }
    return chunks;
}

// initialise les surfaces
int *init_surfaces(void)
{
    // initialisation de la seed
    init_seed();
    // allocation de la mémoire
    int *surfaces = malloc(LENGTH * sizeof(int));

    // la zone de départ est constituée d'herbe
    for (int i = 0; i < 7; i++)
    {
        surfaces[i] = LAWN;
    }

    for (int i = 7; i < LENGTH; i++)
    {
        // chaque ligne est une surface aléatoire parmi les 4 possibles
        //10% de chance d'avoir les rails, 30% de chances pour les autres surfaces
        int r = rand()%10;
        if(r<3){
            surfaces[i] = LAWN;
        }else if(r<6){
            surfaces[i] = ROAD;
        }else if(r<9){
            surfaces[i] = RIVER;
        }
        else{
            surfaces[i] = RAILS;
        }
    }
    return surfaces;
}

// initialise la map
map *init_map(void)
{
    // initialisation des composantes grâce aux fonctions auxiliaires
    int *surfaces = init_surfaces();
    chunk **chunks = init_chunks(surfaces);

    // allocation mémoire de la map
    map *m = malloc(sizeof(map));

    // ajout des valeurs
    m->chunks = chunks;
    m->player = START; // constante définie dans map.h
    m->surfaces = surfaces;
    m->offset_chunk = 0;
    m->score = 0;
    m->argent = 0;

    return m;
}

// effectue un roulement de chunk sur la map
void one_roll(map *m, int score)
{
    // génération d'une nouvelle surface
    int new_surface = rand() % 4;
    // roulement des surfaces
    for (int i = 0; i < LENGTH - 1; i++)
    {
        m->surfaces[i] = m->surfaces[i + 1];
    }
    m->surfaces[LENGTH - 1] = new_surface;

    // génération du nouveau chunk
    chunk *c = generate_chunk(new_surface, score);

    // roulement des chunks
    free_chunk(m->chunks[0]);
    for (int i = 0; i < LENGTH - 1; i++)
    {
        m->chunks[i] = m->chunks[i + 1];
    }
    m->chunks[LENGTH - 1] = c;
    m->offset_chunk = m->offset_chunk + 1;
    m->score = score + 1;
}

// fonction auxiliaire pour afficher un tableau d'int (int*)
void print_array(int *arr, int len)
{
    printf("[");
    for (int i = 0; i < len - 1; i++)
    {
        printf("%d,", arr[i]);
    }
    printf("%d]\n", arr[len - 1]);
}

// fonction valeur absolue
int abs(int x)
{
    if (x >= 0)
    {
        return x;
    }
    return -x;
}

// déplace les objets sur un chunk
bool move_objects_chunk(chunk *c, int surface, float previous_frame, coord *player, int y_chunk)
{
    float current_time = get_time();
    float delta_time = current_time - previous_frame;
    float delta_pos = delta_time * c->velocity;
    float new_pos;

    // déplacement des objets mobiles sur route et eau
    if (surface == ROAD || surface == RIVER)
    {
        for (int i = 0; i < c->objects->size; i++)
        {
            new_pos = c->objects->positions[i] + delta_pos;

            // Réduction modulo WIDTH pour cycler
            if (new_pos >= WIDTH)
            {
                new_pos = fmod(new_pos, WIDTH);
            }
            else if (new_pos < 0)
            {
                new_pos = fmod(new_pos + WIDTH, WIDTH); // gère le négatif
            }

            c->objects->positions[i] = new_pos;
        }
    }

    // si on déplace le train il a un modulo spécial
    if (surface == RAILS)
    {
        new_pos = c->objects->positions[0] + delta_pos;

        // On garde la position dans [-TRAIN_OFFSET, WIDTH + TRAIN_OFFSET[
        // Intervalle de taille WIDTH + 2 * TRAIN_OFFSET

        float range = WIDTH + 2 * TRAIN_OFFSET;
        new_pos = fmod(new_pos + TRAIN_OFFSET, range); // décalage pour avoir du [0, range[
        if (new_pos < 0)
            new_pos += range;    // sécurité si fmod retourne un négatif
        new_pos -= TRAIN_OFFSET; // on recentre l’intervalle

        c->objects->positions[0] = new_pos;
    }

    // si on a une rivière alors on déplace aussi les pièces et le joueur
    if (surface == RIVER)
    {
        // d'abord les pièces
        for (int i = 0; i < c->powerups->size; i++)
        {
            new_pos = c->powerups->positions[i] + delta_pos;

            // Réduction modulo pour cycler
            if (new_pos >= WIDTH)
            {
                new_pos = fmod(new_pos, WIDTH);
            }
            else if (new_pos < 0)
            {
                new_pos = fmod(new_pos + WIDTH, WIDTH);
            }

            c->powerups->positions[i] = new_pos;
        }
        if (player->y == y_chunk)
        {
            // on déplace le joueur si il est sur le chunk
            player->x += delta_pos;
        }
    }
    // si le chunk est un voie ferrée et que le train est assez proche on déclenche l'alarme
    if (surface == RAILS && fabs(c->objects->positions[0]) < TRIGGER)
    {
        return true;
    }
    // sinon non
    return false;
}

// déplace les objets
bool *move_objects(map *m, float previous_frame)
{
    bool *trigtab = malloc(LENGTH * sizeof(bool));
    // on bouge les objets de chaque chunk
    for (int i = 0; i < LENGTH; i++)
    {
        trigtab[i] = move_objects_chunk(m->chunks[i], m->surfaces[i], previous_frame, &m->player, i);
    }
    return trigtab;
}

// libère un chunk
void free_chunk(chunk *c)
{
    // on libère les obstacles
    if (c->objects)
    {
        if (c->objects->positions)
            free(c->objects->positions);
        if (c->objects->types)
            free(c->objects->types);
        free(c->objects);
    }
    // on libère les powerups
    if (c->powerups)
    {
        if (c->powerups->positions)
            free(c->powerups->positions);
        if (c->powerups->types)
            free(c->powerups->types);
        free(c->powerups);
    }
    // et on libère le chunk
    free(c);
}

// libère la map
void free_map(map *m)
{

    // on parcourt les chunks pour les libérer un à un
    for (int i = 0; i < LENGTH; i++)
    {
        free_chunk(m->chunks[i]);
    }

    // libération des chunks
    free(m->chunks);

    // on libère les surfaces et enfin la map
    free(m->surfaces);
    free(m);
}
