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

-- Insertion des objets depuis le fichier objets.txt
INSERT OR IGNORE INTO objets (id, nom, class, score) VALUES
(0, 'voiture_bleu', 'vehicle', 0),
(1, 'voiture_verte', 'vehicle', 0),
(2, 'voiture_orange', 'vehicle', 0),
(3, 'voiture_violette', 'vehicle', 0),
(4, 'voiture_violette', 'vehicle', 0),
(5, 'voiture_police', 'vehicle', 0),
(6, 'camion_police', 'vehicle', 0),
(7, 'train', 'train', 0),
(8, 'taxi', 'vehicle', 0),
(9, 'voiture_course', 'vehicle', 0),
(10, 'herbe1', 'terrain_herbe', 0),
(11, 'herbe2', 'terrain_herbe', 0),
(12, 'routeT1', 'terrain_route', 0),
(13, 'routeT2', 'terrain_route', 0),
(14, 'routeT3', 'terrain_route', 0),
(15, 'riviere', 'terrain_eau', 0),
(16, 'voie_ferree', 'terrain_train', 0),
(17, 'feu_clignotant', 'clignotant', 0),
(18, 'troncL3', 'trunk', 0),
(19, 'troncL2', 'trunk', 0),
(20, 'troncL1', 'trunk', 100),
(21, 'nenuphar', 'nenuphar', 0),
(22, 'rocher', 'herbe', 0),
(23, 'souche_arbre', 'herbe', 0),
(24, 'arbreT1', 'herbe', 0),
(25, 'arbreT2', 'herbe', 0),
(26, 'arbreT3', 'herbe', 0),
(27, 'piece', 'piece', 0);

-- Réinitialisation de la séquence d'autoincrement pour qu'elle continue après la dernière valeur
UPDATE sqlite_sequence SET seq = 27 WHERE name = 'objets';
