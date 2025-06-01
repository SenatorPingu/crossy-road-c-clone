#include <stdio.h>
#include <stdlib.h>
#include "../src/data_base.h"
#include <assert.h>


//commande prérpocesseur
#define DB_NAME_TEST "db/test.db"
//on suppose que ouvrir_connection et fermer_connection n'ont pas besoin de test ils sont compris dans initialise
//permet de creer de reinitialiser la base de donnée entre les testes
void reinitialiser_base_de_donnees(void) {
    remove(DB_NAME_TEST);
    assert(initialiser_base_de_donnees_depuis_fichier(DB_NAME_TEST) == 1);
}

//teste la fonction associée à initialise 
void test_initialiser_base_de_donnees_depuis_fichier(void) {
    remove(DB_NAME_TEST);
    assert(initialiser_base_de_donnees_depuis_fichier(DB_NAME_TEST) == 1);

    sqlite3 *db;
    int rc = sqlite3_open(DB_NAME_TEST, &db);
    assert(rc == SQLITE_OK);
    
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "SELECT name FROM sqlite_master WHERE type='table' AND name='partie'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    sqlite3_finalize(stmt);
    
    rc = sqlite3_prepare_v2(db, "SELECT name FROM sqlite_master WHERE type='table' AND name='skins'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    sqlite3_finalize(stmt);
    
    rc = sqlite3_prepare_v2(db, "SELECT name FROM sqlite_master WHERE type='table' AND name='joueur_skins'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    sqlite3_finalize(stmt);

    sqlite3_close(db);
    printf("Test initialiser_base_de_donnees_depuis_fichier: OK\n");
}

//teste ajouter partie
void test_ajouter_partie(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_partie(db, 150, 25);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM partie WHERE score = 150 AND argent_gagne = 25", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test ajouter_partie: OK\n");
}
//test ajouter skin à la base donnée
void test_ajouter_skin(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_skin(db, "skin_test", 150, "fichier_test");
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM skins WHERE nom = 'skin_test' AND prix = 150 AND fichier = 'fichier_test'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test ajouter_skin: OK\n");
}
//test l'ajout de skin au joueur
void test_ajouter_joueur_skins(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    char *sql = "INSERT INTO skins (id, nom, prix, fichier) VALUES (42, 'test_skin', 100, 'test_fichier')";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    ajouter_joueur_skins(db, 42);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM joueur_skins WHERE skin_id = 42", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    
    fermer_connection(db);
    printf("Test ajouter_joueur_skins: OK\n");
}

//teste la récupération de l'argent totale du joueur
void test_argent_joueur(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    
    char *sql = "INSERT INTO partie (score, argent_gagne) VALUES (100, 25), (200, 50)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    
    int argent = argent_joueur(db);
    assert(argent == 75);
    fermer_connection(db);
    printf("Test argent_joueur: OK\n");
}


//test la récupération du meilleur score du joueur
void test_meilleur_score(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    
    char *sql = "INSERT INTO partie (score, argent_gagne) VALUES (100, 10)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(meilleur_score(db) == 100);
    
    sql = "INSERT INTO partie (score, argent_gagne) VALUES (200, 20)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(meilleur_score(db) == 200);
    
    fermer_connection(db);
    printf("Test meilleur_score: OK\n");
}

//test le nombre de parties effectués par le joueur

void test_nombre_parties(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    
    char *sql = "INSERT INTO partie (score, argent_gagne) VALUES (100, 10)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(nombre_parties(db) == 1);
    
    sql = "INSERT INTO partie (score, argent_gagne) VALUES (200, 20)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(nombre_parties(db) == 2);
    
    fermer_connection(db);
    printf("Test nombre_parties: OK\n");
}
//test l'ajout d'objets à la base de donnée(seulement au niveau du compte)
void test_ajouter_objets(void){
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "name_test", "class_test");
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM objets WHERE nom = 'name_test'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test ajouter_objets: OK\n");
}

//test l'ajout de maps à la base de donnée(seulement au niveau du compte)
void test_ajouter_maps(void){
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_maps(db, "name_test", "fichier_test");
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM maps WHERE nom = 'name_test' AND fichier = 'fichier_test'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test ajouter_maps: OK\n");
}
//test l'ajout d'objets à une map(seulement au niveau du compte)
void test_ajouter_map_objets(void){
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_maps(db, "name_test", "fichier_test");
    ajouter_objets(db, "objet_test", "class_test");
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT id FROM maps WHERE nom = 'name_test'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int map_id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    rc = sqlite3_prepare_v2(db, "SELECT id FROM objets WHERE nom = 'objet_test'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int objet_id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    ajouter_map_objets(db, map_id, objet_id, "test_fichier");
    rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM map_objets WHERE map_id = ? AND objet_id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, map_id);
    sqlite3_bind_int(stmt, 2, objet_id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test ajouter_map_objets: OK\n");
}
//test get_vehicle
void test_get_vehicle(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "vehicle1", "vehicle");
    ajouter_objets(db, "vehicle2", "vehicle");
    int id = get_vehicle(db);
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT class FROM objets WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    const char* class = (const char*)sqlite3_column_text(stmt, 0);
    assert(strcmp(class, "vehicle") == 0);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_vehicle: OK\n");
}

//test get_trunk
void test_get_trunk(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    char *sql = "INSERT INTO objets (nom, class, score) VALUES ('trunk1', 'trunk', 0), ('trunk2', 'trunk', 100), ('trunk3', 'trunk', 0)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    int id = get_trunk(db, 90);  // teste avec un score de 90, c'est pareil si le score était supérieur à 100
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT score FROM objets WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int score = sqlite3_column_int(stmt, 0);
    assert(score <= 90);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_trunk: OK\n");
}

//test get_obstacle
void test_get_obstacle(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "obstacle1", "obstacle");
    ajouter_objets(db, "obstacle2", "obstacle");
    int id = get_obstacle(db);
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT class FROM objets WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    const char* class = (const char*)sqlite3_column_text(stmt, 0);
    assert(strcmp(class, "obstacle") == 0);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_obstacle: OK\n");
}

// test get_map_id
void test_get_map_id(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_maps(db, "map_test", "fichier_test.png");
    int id = get_map_id(db, "map_test");
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT nom FROM maps WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    const char* nom = (const char*)sqlite3_column_text(stmt, 0);
    assert(strcmp(nom, "map_test") == 0);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_map_id: OK\n");
}

//test get_fichier_objet
void test_get_fichier_objet(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_maps(db, "map_test", "map_file.png");
    ajouter_objets(db, "objet_test", "obstacle");
    int map_id = get_map_id(db, "map_test");
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT id FROM objets WHERE nom = 'objet_test'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int objet_id = sqlite3_column_int(stmt, 0);
    sqlite3_finalize(stmt);
    ajouter_map_objets(db, map_id, objet_id, "test_sprite.png");
    char *fichier = get_fichier_objet(db, map_id, objet_id);
    assert(fichier != NULL);
    assert(strcmp(fichier, "test_sprite.png") == 0);
    free(fichier); // attention il faut bien free parce qu'on utilise strdup dans la fonction
    fermer_connection(db);
    printf("Test get_fichier_objet: OK\n");
}

//test ajouter_son

void test_ajouter_son(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_son(db, "son_test", "son_file.wav");
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM sons WHERE nom = 'son_test' AND fichier = 'son_file.wav'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test ajouter_son: OK\n");
}
//test get_fichier_sons
void test_get_fichier_sons(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_son(db, "son_test", "son_file.wav");
    char *fichier = get_fichier_sons(db, "son_test");
    assert(fichier != NULL);
    assert(strcmp(fichier, "son_file.wav") == 0);
    free(fichier); // attention il faut bien free parce qu'on utilise strdup dans la fonction
    fermer_connection(db);
    printf("Test get_fichier_sons: OK\n");
}


//test get_train   
void test_get_train(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "train1", "train");
    ajouter_objets(db, "train2", "train");
    int id = get_train(db);
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT class FROM objets WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    const char* class = (const char*)sqlite3_column_text(stmt, 0);
    assert(strcmp(class, "train") == 0);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_train: OK\n");
}
//test get_clignotant
void test_get_clignotant(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "clignotant1", "clignotant");
    ajouter_objets(db, "clignotant2", "clignotant");
    int id = get_clignotant(db);
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT class FROM objets WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    const char* class = (const char*)sqlite3_column_text(stmt, 0);
    assert(strcmp(class, "clignotant") == 0);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_clignotant: OK\n");
}
//test get_nenuphar
void test_get_nenuphar(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "nenuphar1", "nenuphar");
    ajouter_objets(db, "nenuphar2", "nenuphar");
    int id = get_nenuphar(db);
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT class FROM objets WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    const char* class = (const char*)sqlite3_column_text(stmt, 0);
    assert(strcmp(class, "nenuphar") == 0);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_nenuphar: OK\n");
}
//test get_piece
void test_get_piece(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "piece1", "piece");
    ajouter_objets(db, "piece2", "piece");
    int id = get_piece(db);
    assert(id >= 0);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT class FROM objets WHERE id = ?", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    sqlite3_bind_int(stmt, 1, id);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    const char* class = (const char*)sqlite3_column_text(stmt, 0);
    assert(strcmp(class, "piece") == 0);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test get_piece: OK\n");
}

//test de count_objets
void test_count_objets(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_objets(db, "objet1", "class1");
    ajouter_objets(db, "objet2", "class2");
    int count = count_objets(db);
    assert(count == 36+2);
    fermer_connection(db);
    printf("Test count_objets: OK\n");
}
//test de count_skins
void test_count_skins(void) {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME_TEST);
    ajouter_skin(db, "skin1", 100, "fichier1");
    ajouter_skin(db, "skin2", 200, "fichier2");
    int count = count_skins(db);
    assert(count == 3);
    fermer_connection(db);
    printf("Test count_skins: OK\n");
}


#ifndef TESTS_DB
#define TESTS_DB
int main(void) {
    test_initialiser_base_de_donnees_depuis_fichier();
    test_ajouter_partie();
    test_ajouter_skin();
    test_ajouter_joueur_skins();
    test_argent_joueur();
    test_meilleur_score();
    test_nombre_parties();
    test_ajouter_objets();
    test_ajouter_maps();
    test_ajouter_map_objets();
    test_get_vehicle();
    test_get_trunk();
    test_get_obstacle();
    test_get_map_id();
    test_get_fichier_objet();
    test_get_train();
    test_get_clignotant();
    test_get_nenuphar();
    test_get_piece();
    test_ajouter_son();
    test_get_fichier_sons();
    test_count_objets();
    test_count_skins();
    remove(DB_NAME_TEST);
    sqlite3 *db = ouvrir_connection(DB_NAME);
    char *filename1 = get_fichier_objet(db, 0, 0);
    char *filename2 = get_fichier_objet(db, 0, 5);
    printf("Filename: %s\n", filename1);
    free(filename1);
    printf("Filename: %s\n", filename2);
    free(filename2);
    fermer_connection(db);
    afficher_base_de_donnees(DB_NAME);
    return 0;
}
#endif
