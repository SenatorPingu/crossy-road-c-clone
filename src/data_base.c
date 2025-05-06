#include <stdio.h>
#include <stdlib.h>
#include "data_base.h"
#define FICHIER_SQL "db/schema.sql"
//permet d'ouvir la connexion avec une base de donnée creer au préalable et renvoie la connexion
sqlite3* ouvrir_connection(const char* db_name) {
    sqlite3 *db;
    int rc = sqlite3_open(db_name, &db);

    if (rc) {
        fprintf(stderr, "Impossible d'ouvrir la base de donnée: %s\n", sqlite3_errmsg(db));
        return NULL;
    } 
    
    return db;
}

//permet de fermer la connexion 
void fermer_connection(sqlite3* db) {
    sqlite3_close(db);
}

//creer un fichier bd teste
int initialiser_base_de_donnees_depuis_fichier(const char *db_name) {
    sqlite3 *db = ouvrir_connection(db_name);
    if (db == NULL) {
        fprintf(stderr, "Impossible d'ouvrir la base de données: %s\n", db_name);
        return 0;
    }
    
    FILE *file = fopen(FICHIER_SQL, "r");
    if (file == NULL) {
        fprintf(stderr, "Impossible d'ouvrir le fichier SQL: %s\n", FICHIER_SQL);
        fermer_connection(db);
        return 0;
    }
    
    fseek(file, 0, SEEK_END);
    long fsize = ftell(file);
    fseek(file, 0, SEEK_SET);
    char *sql = malloc(fsize + 1);
    if (sql == NULL) {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        fclose(file);
        fermer_connection(db);
        return 0;
    }
    fread(sql, fsize, 1, file);
    fclose(file);
    sql[fsize] = 0;
    
    char *error_message = NULL;
    int rc = sqlite3_exec(db, sql, NULL, NULL, &error_message);
    free(sql);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Erreur SQL: %s\n", error_message);
        sqlite3_free(error_message);
        fermer_connection(db);
        return 0;
    }
    
    fermer_connection(db);
    return 1;
}

//permet directement d'ajouter une partie à la base donnée
void ajouter_partie(sqlite3 *db, const int score, const int argent_gagne){
    char *sql = "INSERT INTO partie (score, argent_gagne) VALUES (?, ?)";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, score);
    sqlite3_bind_int(stmt, 2, argent_gagne);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);
}

//ajopute un skin avec son prix et son nom dans la base donnée
void ajouter_skin(sqlite3 *db, const char *nom, const int prix, const char *fichier) {
    char *sql = "INSERT INTO skins (nom, prix, fichier) VALUES (?, ?, ?)";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_text(stmt, 1, nom, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, prix);
    sqlite3_bind_text(stmt, 3, fichier, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);
}

//ajouter des objets
void ajouter_objets(sqlite3 *db, const char *nom, const char *class) {
    char *sql = "INSERT INTO objets (nom, class) VALUES (?, ?)";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_text(stmt, 1, nom, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, class, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);
    
}

//ajouter des maps
void ajouter_maps(sqlite3 *db, const char *nom, const char *fichier) {
    char *sql = "INSERT INTO maps (nom, fichier) VALUES (?, ?)";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_text(stmt, 1, nom, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, fichier, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);

}

//ajouter des objets dans une map
void ajouter_map_objets(sqlite3 *db, const int map_id, const int objet_id, const char *fichier) {
    char *sql = "INSERT INTO map_objets (map_id, objet_id, fichier) VALUES (?, ?, ?)";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, map_id);
    sqlite3_bind_int(stmt, 2, objet_id);
    sqlite3_bind_text(stmt, 3, fichier, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);
}

//ajoute un skin à la liste des skins de joueur
void ajouter_joueur_skins(sqlite3 *db, const int skin_id) {
    char *sql = "INSERT INTO joueur_skins (skin_id) VALUES (?)";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_int(stmt, 1, skin_id);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);
}

//renvoie l'argent total du joueur
int argent_joueur(sqlite3 *db) {
    char *sql = "SELECT SUM(argent_gagne) FROM partie";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int argent = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return argent;
}

//best score 
int meilleur_score(sqlite3 *db) {
    char *sql = "SELECT MAX(score) FROM partie";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int score = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return score;
}


//renvoie le nombre de parties que le joueur à déjà joué 
int nombre_parties(sqlite3 *db) {
    char *sql = "SELECT COUNT(*) FROM partie";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int nombre = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return nombre;
}

//permet d'obtenir l'id d'un obstacle aléatoire
int get_obstacle(sqlite3 *db){
    char *sql = "SELECT id FROM objets WHERE class = 'obstacle' ORDER BY RANDOM() LIMIT 1";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}

//permet d'obtenir l'id d'un véhicule aléatoire
int get_vehicle(sqlite3 *db){
    char *sql = "SELECT id FROM objets WHERE class = 'vehicle' ORDER BY RANDOM() LIMIT 1";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}
//permet d'obtenir l'id d'un tronc en fonction du score du joueur et de manière aléatoire
int get_trunk(sqlite3 *db, int score){
    char *sql = "SELECT id FROM objets WHERE class = 'trunk' AND score <= ? ORDER BY RANDOM() LIMIT 1";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_int(stmt, 1, score);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}

//permet de recupérer l'id d'une map grâce à son nom
int get_map_id(sqlite3 *db, const char *nom) {
    char *sql = "SELECT id FROM maps WHERE nom = ?";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    sqlite3_bind_text(stmt, 1, nom, -1, SQLITE_STATIC);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}

//permet de retourner un train aléatoirement
int get_train(sqlite3 *db){
    char *sql = "SELECT id FROM objets WHERE class = 'train' ORDER BY RANDOM() LIMIT 1";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}
//permet de retourner un piece aléatoirement
int get_piece(sqlite3 *db){
    char *sql = "SELECT id FROM objets WHERE class = 'piece' ORDER BY RANDOM() LIMIT 1";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}
//permet de récuperer un clignotant aléatoirement
int get_clignotant(sqlite3 *db){
    char *sql = "SELECT id FROM objets WHERE class = 'clignotant' ORDER BY RANDOM() LIMIT 1";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}
//permet de récuperer un nenuphare aléatoirement
int get_nenuphar(sqlite3 *db){
    char *sql = "SELECT id FROM objets WHERE class = 'nenuphar' ORDER BY RANDOM() LIMIT 1";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return -1;
    }
    int id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    return id;
}

//permet de recupérer le fichier objet grâce à l'id de la map et l'id de l'objet
char *get_fichier_objet(sqlite3 *db, const int map_id, const int objet_id) {
    char *sql = "SELECT fichier FROM map_objets WHERE map_id = ? AND objet_id = ?";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return NULL;
    }
    sqlite3_bind_int(stmt, 1, map_id);
    sqlite3_bind_int(stmt, 2, objet_id);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return NULL;
    }
    const char *fichier = (const char *)sqlite3_column_text(stmt, 0);
    char *result = strdup(fichier);
    sqlite3_finalize(stmt);
    return result;
}

//permet de recuperer le fichier son d'un objet
char *get_fichier_son_objet(sqlite3 *db, const int objet_id, const int map_id) {
    char *sql = "SELECT fichier FROM son_objets WHERE objet_id = ? AND map_id = ?";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return NULL;
    }
    
    sqlite3_bind_int(stmt, 1, objet_id);
    sqlite3_bind_int(stmt, 2, map_id);
    
    rc = sqlite3_step(stmt);
    
    if (rc != SQLITE_ROW) {
        fprintf(stderr, "Impossible d'exécuter la requête ou aucun son trouvé pour objet_id=%d et map_id=%d: %s\n", 
                objet_id, map_id, sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return NULL;
    }
    
    const char *fichier = (const char *)sqlite3_column_text(stmt, 0);
    char *result = strdup(fichier);
    
    sqlite3_finalize(stmt);
    return result;
}


//permet de récuperer la taille d'un objet(type voiture etc ...)
int len(const int id){
    return 0;
}


