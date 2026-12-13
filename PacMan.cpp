#include "PacMan.h"

NodeRow* createRowNode(int row) {
    NodeRow* newRow = new NodeRow;
    newRow->row = row;
    newRow->firstCell = nullptr;
    newRow->nextRow = nullptr;
    return newRow;
}

NodeCell* createCellNode(int col, char tile) {
    NodeCell* newCell = new NodeCell;
    newCell->col = col;
    newCell->tile = tile;
    newCell->next = nullptr;
    return newCell;
}

void addRowFirst(PacmanMap& map, int row) {
    NodeRow* newRow = createRowNode(row);
    newRow->nextRow = map.firstRow;
    map.firstRow = newRow;
    map.rows++;
}

void addRowLast(PacmanMap& map, int row) {
    NodeRow* newRow = createRowNode(row);
    if (map.firstRow == nullptr) {
        map.firstRow = newRow;
    } else {
        NodeRow* curr = map.firstRow;
        while (curr->nextRow != nullptr) {
            curr = curr->nextRow;
        }
        curr->nextRow = newRow;
    }
    map.rows++;
}

void addCellFirst(NodeRow* rowNode, int col, char tile) {
    if (rowNode == nullptr) return;
    NodeCell* newCell = createCellNode(col, tile);
    newCell->next = rowNode->firstCell;
    rowNode->firstCell = newCell;
}

void addCellLast(NodeRow* rowNode, int col, char tile) {
    if (rowNode == nullptr) return;
    NodeCell* newCell = createCellNode(col, tile);
    if (rowNode->firstCell == nullptr) {
        rowNode->firstCell = newCell;
    } else {
        NodeCell* curr = rowNode->firstCell;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newCell;
    }
}

void initMap(PacmanMap& map) {
    map.firstRow = nullptr;
    map.rows = 0;
    map.cols = 0;
    map.pacmanRow = 1;
    map.pacmanCol = 1;
    map.score = 0;
    map.remainingDots = 0;
}

void buildDefaultLayout(PacmanMap& map) {
    clearMap(map);

    const int R = 7;
    const int C = 11;
    map.cols = C;

    const char layout[R][C + 1] = {
        "###########",
        "#P...#...O#",
        "#.###.###.#",
        "#.........#",
        "#.###.###.#",
        "#O...#....#",
        "###########"
    };

    for (int r = R - 1; r >= 0; r--) {
        addRowFirst(map, r);
        NodeRow* targetRow = map.firstRow;

        for (int c = 0; c < C; c++) {
            char ch = layout[r][c];
            if (ch == 'P') {
                map.pacmanRow = r;
                map.pacmanCol = c;
            } else if (ch == '.' || ch == 'O') {
                map.remainingDots++;
            }
            addCellLast(targetRow, c, ch);
        }
    }
}

NodeRow* getRowNode(const PacmanMap& map, int r) {
    NodeRow* curr = map.firstRow;
    while (curr != nullptr) {
        if (curr->row == r) return curr;
        curr = curr->nextRow;
    }
    return nullptr;
}

NodeCell* getCellNode(const PacmanMap& map, int r, int c) {
    NodeRow* rowNode = getRowNode(map, r);
    if (rowNode == nullptr) return nullptr;

    NodeCell* cell = rowNode->firstCell;
    while (cell != nullptr) {
        if (cell->col == c) return cell;
        cell = cell->next;
    }
    return nullptr;
}

bool isWall(const PacmanMap& map, int r, int c) {
    NodeCell* cell = getCellNode(map, r, c);
    if (cell == nullptr) return true;
    return cell->tile == '#';
}

void movePacman(PacmanMap& map, char input) {
    int dr = 0, dc = 0;
    if (input == 'w' || input == 'W') dr = -1;
    else if (input == 's' || input == 'S') dr = 1;
    else if (input == 'a' || input == 'A') dc = -1;
    else if (input == 'd' || input == 'D') dc = 1;
    else return;

    int nextR = map.pacmanRow + dr;
    int nextC = map.pacmanCol + dc;

    if (isWall(map, nextR, nextC)) {
        return;
    }

    NodeCell* oldCell = getCellNode(map, map.pacmanRow, map.pacmanCol);
    NodeCell* newCell = getCellNode(map, nextR, nextC);

    if (oldCell != nullptr && newCell != nullptr) {
        if (newCell->tile == '.') {
            map.score += 10;
            map.remainingDots--;
        } else if (newCell->tile == 'O') {
            map.score += 50;
            map.remainingDots--;
        }

        oldCell->tile = ' ';
        newCell->tile = 'P';
        map.pacmanRow = nextR;
        map.pacmanCol = nextC;
    }
}

void printMap(const PacmanMap& map) {
    cout << "Skor: " << map.score << " | Sisa Dot/Pellet: " << map.remainingDots << "\n";
    NodeRow* rPtr = map.firstRow;
    while (rPtr != nullptr) {
        NodeCell* cPtr = rPtr->firstCell;
        while (cPtr != nullptr) {
            cout << cPtr->tile << ' ';
            cPtr = cPtr->next;
        }
        cout << '\n';
        rPtr = rPtr->nextRow;
    }
    cout << "Kontrol: [W] Atas, [S] Bawah, [A] Kiri, [D] Kanan, [Q] Keluar\n";
}

void clearMap(PacmanMap& map) {
    NodeRow* rPtr = map.firstRow;
    while (rPtr != nullptr) {
        NodeCell* cPtr = rPtr->firstCell;
        while (cPtr != nullptr) {
            NodeCell* tempCell = cPtr;
            cPtr = cPtr->next;
            delete tempCell;
        }
        NodeRow* tempRow = rPtr;
        rPtr = rPtr->nextRow;
        delete tempRow;
    }
    map.firstRow = nullptr;
    map.rows = 0;
    map.cols = 0;
    map.remainingDots = 0;
}
