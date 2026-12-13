#include <iostream>
#include <conio.h>
#include <cstdlib>
#include "PacMan.h"
using namespace std;

int main() {
    PacmanMap gameMap;
    initMap(gameMap);
    buildDefaultLayout(gameMap);

    while (true) {
        system("cls");
        printMap(gameMap);

        if (gameMap.remainingDots == 0) {
            cout << "Semua dot dan power pellet habis! Kamu menang!\n";
            break;
        }

        int rawKey = _getch();
        // Buang byte kedua jika tombol khusus / arrow key ditekan agar tidak merusak input berikutnya
        if (rawKey == 0 || rawKey == 224) {
            if (_kbhit()) {
                _getch();
            }
            continue;
        }

        char cmd = static_cast<char>(rawKey);
        if (cmd == 'q' || cmd == 'Q') {
            cout << "Permainan dihentikan.\n";
            break;
        }

        movePacman(gameMap, cmd);
    }

    clearMap(gameMap);
    system("pause");
    return 0;
}
