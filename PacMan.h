#ifndef PACMAN_H_INCLUDED
#define PACMAN_H_INCLUDED
#include <iostream>
using namespace std;

// Node tingkat ke-2 (Kolom / Sel pada suatu baris) -> SLL per baris
struct NodeCell {
    int col;
    char tile;       // '#' = dinding, '.' = dot, 'O' = power pellet, ' ' = kosong, 'P' = Pac-Man
    NodeCell* next;
};

// Node tingkat ke-1 (Baris) -> SLL utama
struct NodeRow {
    int row;
    NodeCell* firstCell; // Head SLL kolom untuk baris ini
    NodeRow* nextRow;
};

// Struktur utama Multi Linked List untuk peta Pac-Man
struct PacmanMap {
    NodeRow* firstRow;
    int rows;
    int cols;
    int pacmanRow;
    int pacmanCol;
    int score;
    int remainingDots;
};

// --- Fungsi ADD terpisah (SLL Baris & SLL Kolom) ---
NodeRow* createRowNode(int row);
NodeCell* createCellNode(int col, char tile);

void addRowFirst(PacmanMap& map, int row);
void addRowLast(PacmanMap& map, int row);

void addCellFirst(NodeRow* rowNode, int col, char tile);
void addCellLast(NodeRow* rowNode, int col, char tile);

// --- Inisialisasi & Tampilan Peta ---
void initMap(PacmanMap& map);
void buildDefaultLayout(PacmanMap& map);
void printMap(const PacmanMap& map);

// --- Akses & Mekanik Game Pac-Man ---
NodeRow* getRowNode(const PacmanMap& map, int r);
NodeCell* getCellNode(const PacmanMap& map, int r, int c);
bool isWall(const PacmanMap& map, int r, int c);
void movePacman(PacmanMap& map, char input);
void clearMap(PacmanMap& map);

#endif
