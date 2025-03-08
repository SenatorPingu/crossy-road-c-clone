-- Création de la table des joueurs
CREATE TABLE IF NOT EXISTS joueurs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT UNIQUE NOT NULL,
    argent INTEGER DEFAULT 0,
    skin TEXT DEFAULT 'default'
);

-- Création de la table des parties
CREATE TABLE IF NOT EXISTS parties (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    joueur_id INTEGER,
    score INTEGER DEFAULT 0,
    argent_gagne INTEGER DEFAULT 0,
    date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (joueur_id) REFERENCES joueurs(id) ON DELETE CASCADE
);
