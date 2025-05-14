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
(12, 'herbe1_ext', '', 0),
(13, 'herbe2', 'terrain_herbe', 0),
(14, 'herbe2_ext', '', 0),

(15, 'routeSaMark', 'terrain_route', 0),
(16, 'routeSaMark_ext', '', 0),
(17, 'routeAvMark', 'terrain_route', 0),
(18, 'routeAvMark_ext', '', 0),

(19, 'riviere', 'terrain_eau', 0),
(20, 'riviere_ext', '', 0),

(21, 'voie_ferree', 'terrain_train', 0),
(22, 'voie_ferree_ext', '', 0),
(23, 'voie_ferree_signal', '', 0),

(19, 'troncL3', 'trunk', 0),
(20, 'troncL2', 'trunk', 0),
(21, 'troncL1', 'trunk', 100),
(22, 'nenuphar', 'nenuphar', 0),
(23, 'rocher', 'obstacle', 0),
(24, 'souche_arbre', 'obstacle', 0),
(25, 'arbreT0', 'obstacle', 0),
(26, 'arbreT1', 'obstacle', 0),
(27, 'arbreT2', 'obstacle', 0),
(28, 'arbreT3', 'obstacle', 0),

(29, 'piece', 'piece', 0),
(30, 'aigle', 'enemy', 0);
UPDATE sqlite_sequence SET seq = 30 WHERE name = 'objets';

-- Ajout de la map par défaut
INSERT OR IGNORE INTO maps (id, nom, fichier) VALUES
(0, 'default', '../3D_Assets/AllTiles.gox');
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'maps';
--ajout des objets de la map
INSERT OR IGNORE INTO map_objets (map_id, objet_id, fichier) VALUES
(0, 0, '3D_Assets/Vehicles/BlueCar.ply'),
(0, 1, '3D_Assets/Vehicles/GreenCar.ply'),
(0, 2, '3D_Assets/Vehicles/OrangeCar.ply'),
(0, 3, '3D_Assets/Vehicles/PurpleCar.ply'),
(0, 4, '3D_Assets/Vehicles/PoliceCar.ply'),
(0, 6, '3D_Assets/Vehicles/RedTruck.ply'),
(0, 7, '3D_Assets/Vehicles/BlueTruck.ply'),
(0, 8, '3D_Assets/Vehicles/Train.ply'),
(0, 9, '3D_Assets/Vehicles/Taxi.ply'),
(0, 10, '3D_Assets/Vehicles/RaceCar.ply'),
(0, 11, '3D_Assets/goxFiles/AllTiles.gox'),
(0, 12, '3D_Assets/goxFiles/AllTiles.gox'),
(0, 13, '3D_Assets/Terrain/MainLawnTileDark.ply'),
(0, 14, '3D_Assets/goxFiles/AllTiles.gox'),
(0, 15, '3D_Assets/goxFiles/AllTiles.gox'),
(0, 16, '3D_Assets/goxFiles/AllTiles.gox'),
(0, 17, '3D_Assets/goxFiles/AllTiles.gox'),
(0, 18, '3D_Assets/goxFiles/AllTiles.gox'),
(0, 19, '3D_Assets/Terrain/LogL3.ply'),
(0, 20, '3D_Assets/Terrain/LogL2.ply'),
(0, 21, '3D_Assets/Terrain/LogL1.ply'),
(0, 22, '3D_Assets/Terrain/Lilypad.ply'),
(0, 23, '3D_Assets/Terrain/Boulder0.ply'),
(0, 24, '3D_Assets/Terrain/Stump.ply'),
(0, 25, '3D_Assets/Terrain/TreeT0.ply'),
(0, 26, '3D_Assets/Terrain/TreeT1.ply'),
(0, 27, '3D_Assets/Terrain/TreeT2.ply'),
(0, 28, '3D_Assets/Terrain/TreeT3.ply'),
(0, 29, '3D_Assets/Objects/Coin.ply'),
(0, 30, '3D_Assets/Enemies/Eagle.ply');
UPDATE sqlite_sequence SET seq = 30 WHERE name = 'map_objets';
--ajout des skins
INSERT OR IGNORE INTO skins (id, nom, prix, fichier) VALUES
(0, 'default', 0, '3D_Assets/Characters/Chicken.ply');
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'skins';

--ajout des skins joueurs
INSERT OR IGNORE INTO joueur_skins (skin_id) VALUES
(0);
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'joueur_skins';
--ajout des sons objets

