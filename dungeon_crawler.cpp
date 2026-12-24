#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    vector<string> map = {
        "#########",
        "#@..$..E#",
        "#.##.##.#",
        "#E....#B#",
        "#########"
    };

    int x = 1, y = 1;
    int hp = 100, gold = 0;

    while (hp > 0) {
        cout << "\nHP: " << hp << " | Gold: " << gold << "\n";
        for (const auto& row : map) cout << row << "\n";

        cout << "Move (W/A/S/D, Q to quit): ";
        char cmd;
        cin >> cmd;
        cmd = toupper(cmd);
        if (cmd == 'Q') break;

        int nx = x, ny = y;
        if (cmd == 'W') ny--;
        else if (cmd == 'S') ny++;
        else if (cmd == 'A') nx--;
        else if (cmd == 'D') nx++;

        char tile = map[ny][nx];
        if (tile == '#') {
            cout << "Hit a wall!\n";
            continue;
        }
        if (tile == '$') {
            gold += 25;
            cout << "Found 25 Gold!\n";
        } else if (tile == 'E') {
            hp -= 20;
            gold += 15;
            cout << "Fought an enemy! Lost 20 HP, gained 15 Gold.\n";
        } else if (tile == 'B') {
            cout << "You defeated the Boss! Final Gold: " << gold << "\n";
            break;
        }

        map[y][x] = '.';
        x = nx; y = ny;
        map[y][x] = '@';
    }

    if (hp <= 0) cout << "Game Over!\n";
    return 0;
}