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
CREATE TABLE IF NOT EXISTS sons (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT NOT NULL,
    fichier TEXT NOT NULL
);


--ajout des données objets
INSERT OR IGNORE INTO objets (id, nom, class, score) VALUES
(0, 'voiture_bleu', 'vehicle', 0),
(1, 'voiture_verte', 'vehicle', 0),
(2, 'voiture_orange', 'vehicle', 0),
(3, 'voiture_violette', 'vehicle', 0),
(4, 'voiture_police', 'vehicle', 0),
(5, 'camion_rouge', 'vehicle', 0),
(6, 'camion_bleu', 'vehicle', 0),
(7, 'train', 'train', 0),
(8, 'taxi', 'vehicle', 0),
(9, 'voiture_course', 'vehicle', 0),

(10, 'herbe1', 'terrain_herbe', 0),
(11, 'herbe1_ext', '', 0),
(12, 'herbe2', 'terrain_herbe', 0),
(13, 'herbe2_ext', '', 0),

(14, 'routeSaMark', 'terrain_route', 0),
(15, 'routeSaMark_ext', '', 0),
(16, 'routeAvMark', 'terrain_route', 0),
(17, 'routeAvMark_ext', '', 0),

(18, 'riviere', 'terrain_eau', 0),
(19, 'riviere_ext', '', 0),

(20, 'voie_ferree', 'terrain_train', 0),
(21, 'voie_ferree_ext', '', 0),
(22, 'voie_ferree_signal', '', 0),
(23, 'voie_ferree_signal_on', '', 0),

(24, 'troncL3', 'trunk', 0),
(25, 'troncL2', 'trunk', 0),
(26, 'troncL1', 'trunk', 100),
(27, 'nenuphar', 'nenuphar', 0),
(28, 'rocher', 'obstacle', 0),
(29, 'souche_arbre', 'obstacle', 0),
(30, 'arbreT0', 'obstacle', 0),
(31, 'arbreT1', 'obstacle', 0),
(32, 'arbreT2', 'obstacle', 0),
(33, 'arbreT3', 'obstacle', 0),

(34, 'piece', 'piece', 0),
(35, 'aigle', 'enemy', 0);
UPDATE sqlite_sequence SET seq = 35 WHERE name = 'objets';

-- Ajout de la map par défaut
INSERT OR IGNORE INTO maps (id, nom, fichier) VALUES
(0, 'default', '3D_Assets/AllTiles.gox');
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'maps';

-- Ajout des objets de la map
INSERT OR IGNORE INTO map_objets (map_id, objet_id, fichier) VALUES
(0, 0, '3D_Assets/Vehicles/BlueCar.ply'),
(0, 1, '3D_Assets/Vehicles/GreenCar.ply'),
(0, 2, '3D_Assets/Vehicles/OrangeCar.ply'),
(0, 3, '3D_Assets/Vehicles/PurpleCar.ply'),
(0, 4, '3D_Assets/Vehicles/PoliceCar.ply'),
(0, 5, '3D_Assets/Vehicles/RedTruck.ply'),
(0, 6, '3D_Assets/Vehicles/BlueTruck.ply'),
(0, 7, '3D_Assets/Vehicles/Train.ply'),
(0, 8, '3D_Assets/Vehicles/Taxi.ply'),
(0, 9, '3D_Assets/Vehicles/RaceCar.ply'),

(0, 10, '3D_Assets/Terrain/MainLawnTileLight.ply'),
(0, 11, '3D_Assets/Terrain/SideLawnTileLight.ply'),
(0, 12, '3D_Assets/Terrain/MainLawnTileDark.ply'),
(0, 13, '3D_Assets/Terrain/SideLawnTileDark.ply'),

(0, 14, '3D_Assets/Terrain/MainRoadTile_SaMark.ply'),
(0, 15, '3D_Assets/Terrain/SideRoadTile_SaMark.ply'),
(0, 16, '3D_Assets/Terrain/MainRoadTile_AvMark.ply'),
(0, 17, '3D_Assets/Terrain/SideRoadTile_AvMark.ply'),

(0, 18, '3D_Assets/Terrain/MainRiverTile.ply'),
(0, 19, '3D_Assets/Terrain/SideRiverTile.ply'),

(0, 20, '3D_Assets/Terrain/MainTracksTile.ply'),
(0, 21, '3D_Assets/Terrain/SideTracksTile.ply'),
(0, 22, '3D_Assets/Terrain/MainTracksTile_Signal.ply'),
(0, 23, '3D_Assets/Terrain/MainTracksTile_SignalOn.ply'),

(0, 24, '3D_Assets/Terrain/LogL3.ply'),
(0, 25, '3D_Assets/Terrain/LogL2.ply'),
(0, 26, '3D_Assets/Terrain/LogL1.ply'),
(0, 27, '3D_Assets/Terrain/Lilypad.ply'),
(0, 28, '3D_Assets/Terrain/Boulder0.ply'),

(0, 29, '3D_Assets/Terrain/Stump.ply'),
(0, 30, '3D_Assets/Terrain/TreeT0.ply'),
(0, 31, '3D_Assets/Terrain/TreeT1.ply'),
(0, 32, '3D_Assets/Terrain/TreeT2.ply'),
(0, 33, '3D_Assets/Terrain/TreeT3.ply'),

(0, 34, '3D_Assets/Objects/Coin.ply'),
(0, 35, '3D_Assets/Enemies/Eagle.ply');
UPDATE sqlite_sequence SET seq = 35 WHERE name = 'map_objets';
--ajout des skins
INSERT OR IGNORE INTO skins (id, nom, prix, fichier) VALUES
(0, 'default', 0, '3D_Assets/Characters/Chicken.ply');
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'skins';

--ajout des skins joueurs
INSERT OR IGNORE INTO joueur_skins (skin_id) VALUES
(0);
UPDATE sqlite_sequence SET seq = 0 WHERE name = 'joueur_skins';

-- Ajout des sons
INSERT OR IGNORE INTO sons (id, nom, fichier) VALUES
(0, 'eau', 'sons/environnement/eau.wav'),
(1, 'nenuphar1', 'sons/environnement/nenuphar1.wav'),
(2, 'nenuphar2', 'sons/environnement/nenuphar2.wav'),
(3, 'piece', 'sons/environnement/piece.wav'),
(4, 'police', 'sons/environnement/police.wav'),
(5, 'rondin1', 'sons/environnement/rondin1.wav'),
(6, 'rondin2', 'sons/environnement/rondin2.wav'),
(7, 'rondin3', 'sons/environnement/rondin3.wav'),
(8, 'rondin4', 'sons/environnement/rondin4.wav'),
(9, 'rondin5', 'sons/environnement/rondin5.wav'),
(10, 'rondin6', 'sons/environnement/rondin6.wav'),

(11, 'loulou_nulachier', 'sons/loulou/nulachier.wav'),
(12, 'loulou_parfait', 'sons/loulou/parfait.wav'),

(13, 'musique1', 'sons/musiques/musique1.wav'),
(14, 'musique2', 'sons/musiques/musique2.wav'),
(15, 'musique3', 'sons/musiques/musique3.wav'),
(16, 'musique4', 'sons/musiques/musique4.wav'),
(17, 'musique5', 'sons/musiques/musique5.wav'),
(18, 'musique6', 'sons/musiques/musique6.wav'),
(19, 'musique7', 'sons/musiques/musique7.wav'),
(20, 'musique8', 'sons/musiques/musique8.wav'),
(21, 'musique9', 'sons/musiques/musique9.wav'),
(22, 'musique10', 'sons/musiques/musique10.wav'),

(23, 'poule1', 'sons/poule/poule1.wav'),
(24, 'poule2', 'sons/poule/poule2.wav'),
(25, 'poule3', 'sons/poule/poule3.wav'),
(26, 'poule4', 'sons/poule/poule4.wav'),
(27, 'poule5', 'sons/poule/poule5.wav'),
(28, 'poule6', 'sons/poule/poule6.wav'),
(29, 'poule7', 'sons/poule/poule7.wav'),
(30, 'poule8', 'sons/poule/poule8.wav'),
(31, 'poule9', 'sons/poule/poule9.wav'),

(32, 'alerte_train', 'sons/vehicules/alerte_train.wav'),
(33, 'camion1', 'sons/vehicules/camion1.wav'),
(34, 'camion2', 'sons/vehicules/camion2.wav'),
(35, 'klaxon1', 'sons/vehicules/klaxon1.wav'),
(36, 'klaxon2', 'sons/vehicules/klaxon2.wav'),
(37, 'passage_train', 'sons/vehicules/passage_train.wav'),
(38, 'voiture1', 'sons/vehicules/voiture1.wav'),
(39, 'voiture2', 'sons/vehicules/voiture2.wav');
UPDATE sqlite_sequence SET seq = 40 WHERE name = 'sons';
