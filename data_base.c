#include <sqlite3.h>
#include <stdio.h>
#include <stdlib.h>
#include "data_base.h"

sqlite3* ouvrir_connection(const char* db_name) {
    sqlite3 *db;
    int rc = sqlite3_open(db_name, &db);

    if (rc) {
        fprintf(stderr, "Impossible d'ouvrir la base de donnée: %s\n", sqlite3_errmsg(db));
        return NULL;
    } else {
        fprintf(stdout, "Base de donnée ouverte avec succès\n");
    }
    return db;
}

void fermer_connection(sqlite3* db) {
    sqlite3_close(db);
}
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

void ajouter_skin(sqlite3 *db, const char *nom, const int prix){
    char *sql = "INSERT INTO skins (nom, prix) VALUES (?, ?)";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, 0);
    if (rc != SQLITE_OK) {
        fprintf(stderr, "Impossible de préparer la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_bind_text(stmt, 1, nom, -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt, 2, prix);
    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        fprintf(stderr, "Impossible d'exécuter la requête: %s\n", sqlite3_errmsg(db));
        return;
    }
    sqlite3_finalize(stmt);
}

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