#pragma once

#include "Character.h"
#include <QString>

// Singleton that owns global game state (current characters + turn + save/load)
class GameManager {
public:
    // Access the single instance
    static GameManager& instance();

    // Current battle state
    character p1;
    character p2;
    int turn = 0;      // 0 = P1, 1 = P2

    // Save the current state to file
    void saveToFile(const QString& filePath = "screaming_beans_save.txt") const;

    // Load state from file into p1, p2, turn (names + hp/maxHP)
    // Returns false if the file is missing or corrupted
    bool loadFromFile(const QString& filePath = "screaming_beans_save.txt");

private:
    GameManager() = default;

    // Disallow copying (classic Singleton)
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;
};
