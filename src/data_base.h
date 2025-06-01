#ifndef DATA_BASE_H
#define DATA_BASE_H
#include <sqlite3.h>
#include <string.h>
#define FICHIER_SQL "db/schema.sql"
#define DB_NAME "db/crossy_road.db"
#define LEN_TRAIN 17
#define LEN_CAR 2
#define LEN_TRUCK 3
#define LEN_LOGL1 1
#define LEN_LOGL2 2
#define LEN_LOGL3 3
#define LEN_Train 17
sqlite3* ouvrir_connection(const char* db_name);
void fermer_connection(sqlite3* db);
int initialiser_base_de_donnees_depuis_fichier(const char *db_name);
void ajouter_partie(sqlite3 *db, const int score, const int argent_gagne);
void ajouter_maps(sqlite3 *db, const char *nom, const char *fichier);
void ajouter_objets(sqlite3 *db, const char *nom, const char *class);
void ajouter_map_objets(sqlite3 *db, int map_id, int objet_id, const char *fichier);
void ajouter_skin(sqlite3 *db, const char *nom, const int prix, const char *fichier);
void ajouter_joueur_skins(sqlite3 *db, const int skin_id);
int argent_joueur(sqlite3 *db);
int meilleur_score(sqlite3 *db);
int nombre_parties(sqlite3 *db);
int get_map_id(sqlite3 *db, const char *nom);
char *get_fichier_objet(sqlite3 *db, const int map_id, const int objet_id);
int get_obstacle(sqlite3 *db);
int get_vehicle(sqlite3 *db);
int get_trunk(sqlite3 *db, int score);
int get_train(sqlite3 *db);
int get_clignotant(sqlite3 *db);
int get_nenuphar(sqlite3 *db);
int get_piece(sqlite3 *db);
int len_movable(const int id);
void afficher_base_de_donnees(const char* db_name);
int count_objets(sqlite3 *db);
int count_skins(sqlite3 *db);
int count_sounds(sqlite3 *db);
char *get_fichier_son_with_id(sqlite3 *db, const int sound_id);
char *get_fichier_sons(sqlite3 *db, char *name);
void ajouter_son(sqlite3 *db, const char *nom, const char *fichier);
#endif


