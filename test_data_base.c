#include <stdio.h>
#include <stdlib.h>
#include "data_base.h"
#include <assert.h>
#include <sqlite3.h>


#define DB_NAME "test.db"
//on suppose que ouvrir_connection et fermer_connection n'ont pas besoin de test
void reinitialiser_base_de_donnees() {
    remove(DB_NAME);
    assert(initialiser_base_de_donnees_depuis_fichier(DB_NAME) == 1);
}

void test_initialiser_base_de_donnees_depuis_fichier() {
    // Supprimer l'ancienne base de test si elle existe
    remove(DB_NAME);
    
    // Initialiser la base de données en utilisant le fichier schema.sql existant
    assert(initialiser_base_de_donnees_depuis_fichier(DB_NAME) == 1);
    
    // Vérifier que les tables ont été créées correctement
    sqlite3 *db;
    int rc = sqlite3_open(DB_NAME, &db);
    assert(rc == SQLITE_OK);
    
    // Vérifier l'existence de la table 'partie'
    sqlite3_stmt *stmt;
    rc = sqlite3_prepare_v2(db, "SELECT name FROM sqlite_master WHERE type='table' AND name='partie'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW); // La table existe
    sqlite3_finalize(stmt);
    
    // Vérifier l'existence de la table 'skins'
    rc = sqlite3_prepare_v2(db, "SELECT name FROM sqlite_master WHERE type='table' AND name='skins'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW); // La table existe
    sqlite3_finalize(stmt);
    
    // Vérifier l'existence de la table 'joueur_skins'
    rc = sqlite3_prepare_v2(db, "SELECT name FROM sqlite_master WHERE type='table' AND name='joueur_skins'", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW); // La table existe
    sqlite3_finalize(stmt);
    // Fermer la connexion à la base de données
    sqlite3_close(db);
    printf("Test initialiser_base_de_donnees_depuis_fichier: OK\n");
}
void test_ajouter_partie() {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME);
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
void test_ajouter_skin() {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME);
    ajouter_skin(db, "skin_test", 150);
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, "SELECT COUNT(*) FROM skins WHERE nom = 'skin_test' AND prix = 150", -1, &stmt, 0);
    assert(rc == SQLITE_OK);
    rc = sqlite3_step(stmt);
    assert(rc == SQLITE_ROW);
    int count = sqlite3_column_int(stmt, 0);
    assert(count == 1);
    sqlite3_finalize(stmt);
    fermer_connection(db);
    printf("Test ajouter_skin: OK\n");
}
void test_ajouter_joueur_skins() {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME);
    char *sql = "INSERT INTO skins (id, nom, prix) VALUES (42, 'test_skin', 100)";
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
void test_argent_joueur() {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME);
    
    // Insertion directe dans la base de données sans utiliser ajouter_partie
    char *sql = "INSERT INTO partie (score, argent_gagne) VALUES (100, 25), (200, 50)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    
    // Test de la fonction argent_joueur
    int argent = argent_joueur(db);
    assert(argent == 75);
    fermer_connection(db);
    printf("Test argent_joueur: OK\n");
}

void test_meilleur_score() {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME);
    
    // Insertion directe dans la base de données sans utiliser ajouter_partie
    char *sql = "INSERT INTO partie (score, argent_gagne) VALUES (100, 10)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(meilleur_score(db) == 100);
    
    // Ajout d'un meilleur score
    sql = "INSERT INTO partie (score, argent_gagne) VALUES (200, 20)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(meilleur_score(db) == 200);
    
    fermer_connection(db);
    printf("Test meilleur_score: OK\n");
}

void test_nombre_parties() {
    reinitialiser_base_de_donnees();
    sqlite3 *db = ouvrir_connection(DB_NAME);
    
    // Insertion directe dans la base de données sans utiliser ajouter_partie
    char *sql = "INSERT INTO partie (score, argent_gagne) VALUES (100, 10)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(nombre_parties(db) == 1);
    
    // Ajout d'une seconde partie
    sql = "INSERT INTO partie (score, argent_gagne) VALUES (200, 20)";
    sqlite3_exec(db, sql, NULL, NULL, NULL);
    assert(nombre_parties(db) == 2);
    
    fermer_connection(db);
    printf("Test nombre_parties: OK\n");
}

int main() {
    test_initialiser_base_de_donnees_depuis_fichier();
    test_ajouter_partie();
    test_ajouter_skin();
    test_ajouter_joueur_skins();
    test_argent_joueur();
    test_meilleur_score();
    test_nombre_parties();
    remove(DB_NAME);
    return 0;
}
