-- Création de la table des skins
CREATE TABLE IF NOT EXISTS skins (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT UNIQUE NOT NULL
);
-- Création de la table des skins du joueur
CREATE TABLE IF NOT EXISTS joueur_skins (
    skin_id INTEGER PRIMARY KEY,
    prix INTEGER DEFAULT 0,
    FOREIGN KEY (skin_id) REFERENCES skins(id) ON DELETE CASCADE
);

-- Création de la table des parties 
CREATE TABLE IF NOT EXISTS parties (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    score INTEGER DEFAULT 0,
    argent_gagne INTEGER DEFAULT 0,
    date TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

