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


-- création de la table son_objets
CREATE TABLE IF NOT EXISTS son_objets (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    objet_id INTEGER NOT NULL,
    map_id INTEGER NOT NULL,
    nom TEXT NOT NULL,
    fichier TEXT NOT NULL,
    FOREIGN KEY (objet_id) REFERENCES objets(id) ON DELETE CASCADE,
    FOREIGN KEY (map_id) REFERENCES maps(id) ON DELETE CASCADE
);



--ajout des données objets
INSERT OR IGNORE INTO objets (id, nom, class, score) VALUES
(0, 'voiture_bleu', 'vehicle', 0),
(1, 'voiture_verte', 'vehicle', 0),
(2, 'voiture_orange', 'vehicle', 0),
(3, 'voiture_violette', 'vehicle', 0),
(4, 'voiture_violette', 'vehicle', 0),
(5, 'voiture_police', 'vehicle', 0),
(6, 'camion_rouge', 'vehicle', 0),
(7, 'camion_bleu', 'vehicle', 0),
(8, 'train', 'train', 0),
(9, 'taxi', 'vehicle', 0),
(10, 'voiture_course', 'vehicle', 0),
(11, 'herbe1', 'terrain_herbe', 0),
(12, 'herbe2', 'terrain_herbe', 0),
(13, 'routeT1', 'terrain_route', 0),
(14, 'routeT2', 'terrain_route', 0),
(15, 'routeT3', 'terrain_route', 0),
(16, 'riviere', 'terrain_eau', 0),
(17, 'voie_ferree', 'terrain_train', 0),
(18, 'feu_clignotant', 'clignotant', 0),
(19, 'troncL3', 'trunk', 0),
(20, 'troncL2', 'trunk', 0),
(21, 'troncL1', 'trunk', 100),
(22, 'nenuphar', 'nenuphar', 0),
(23, 'rocher', 'obstacle', 0),
(24, 'souche_arbre', 'obstacle', 0),
(25, 'arbreT1', 'obstacle', 0),
(26, 'arbreT2', 'obstacle', 0),
(27, 'arbreT3', 'obstacle', 0),
(28, 'piece', 'piece', 0);
UPDATE sqlite_sequence SET seq = 28 WHERE name = 'objets';

-- Ajout de la map par défaut
INSERT OR IGNORE INTO maps (id, nom, fichier) VALUES
(0, 'default', '../3D_Assets/AllTiles.gox');
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'maps';
--ajout des objets de la map
INSERT OR IGNORE INTO map_objets (map_id, objet_id, fichier) VALUES
(0, 0, '../3D_Assets/goxFiles/BlueCar.gox'),
(0, 1, '../3D_Assets/goxFiles/GreenCar.gox'),
(0, 2, '../3D_Assets/goxFiles/OrangeCar.gox'),
(0, 3, '../3D_Assets/goxFiles/PurpleCar.gox'),
(0, 4, '../3D_Assets/goxFiles/PoliceCar.gox'),
(0, 6, '../3D_Assets/goxFiles/RedTruck.gox'),
(0, 7, '../3D_Assets/goxFiles/BlueTruck.gox'),
(0, 8, '../3D_Assets/goxFiles/Train.gox'),
(0, 9, '../3D_Assets/goxFiles/Taxi.gox'),
(0, 10, '../3D_Assets/goxFiles/RaceCar.gox'),
(0, 11, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 12, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 13, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 14, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 15, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 16, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 17, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 18, '../3D_Assets/goxFiles/AllTiles.gox'),
(0, 19, '../3D_Assets/goxFiles/LogL3.gox'),
(0, 20, '../3D_Assets/goxFiles/LogL2.gox'),
(0, 21, '../3D_Assets/goxFiles/LogL1.gox'),
(0, 22, '../3D_Assets/goxFiles/Lilypad.gox'),
(0, 23, '../3D_Assets/goxFiles/Boulder0.gox'),
(0, 24, '../3D_Assets/goxFiles/Stump.gox'),
(0, 25, '../3D_Assets/goxFiles/TreeT1.gox'),
(0, 26, '../3D_Assets/goxFiles/TreeT2.gox'),
(0, 27, '../3D_Assets/goxFiles/TreeT3.gox'),
(0, 28, '../3D_Assets/goxFiles/Coin.gox');
UPDATE sqlite_sequence SET seq = 28 WHERE name = 'map_objets';
--ajout des skins
INSERT OR IGNORE INTO skins (id, nom, prix, fichier) VALUES
(0, 'default', 0, '../3D_Assets/goxFiles/Chicken.gox');
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'skins';

--ajout des skins joueurs
INSERT OR IGNORE INTO joueur_skins (skin_id) VALUES
(0);
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'joueur_skins';
--ajout des sons objets

