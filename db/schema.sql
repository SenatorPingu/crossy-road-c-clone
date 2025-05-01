-- Création de la table des skins
CREATE TABLE IF NOT EXISTS skins (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT UNIQUE NOT NULL,
    prix INTEGER DEFAULT 0,
    fichier TEXT NOT NULL
);

-- Création de la table des skins du joueur
CREATE TABLE IF NOT EXISTS joueur_skins (
    skin_id INTEGER PRIMARY KEY,
    FOREIGN KEY (skin_id) REFERENCES skins(id) ON DELETE CASCADE
);

-- Création de la table des parties 
CREATE TABLE IF NOT EXISTS partie (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    score INTEGER DEFAULT 0,
    argent_gagne INTEGER DEFAULT 0,
    date TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Création de la table des maps
CREATE TABLE IF NOT EXISTS maps (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT UNIQUE NOT NULL,
    fichier TEXT NOT NULL
);

-- Création de la table des objets
CREATE TABLE IF NOT EXISTS objets (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT UNIQUE NOT NULL,
    class TEXT NOT NULL,
    score INTEGER DEFAULT 0
);

-- Création de la table des objets de la map
CREATE TABLE IF NOT EXISTS map_objets (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    map_id INTEGER NOT NULL,
    objet_id INTEGER NOT NULL,
    fichier TEXT NOT NULL,
    FOREIGN KEY (map_id) REFERENCES maps(id) ON DELETE CASCADE,
    FOREIGN KEY (objet_id) REFERENCES objets(id) ON DELETE CASCADE
);

--ajout des objets/map/skins/
