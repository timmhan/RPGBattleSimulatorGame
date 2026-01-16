#include "GameManager.h"
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <algorithm>

GameManager& GameManager::instance()
{
    static GameManager inst;
    return inst;
}

void GameManager::saveToFile(const QString& filePath) const
{
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return;
    }

    QTextStream out(&file);

    // Very simple text format
    out << p1.name << '\n';
    out << p1.hp << ' ' << p1.maxHP << '\n';
    out << p2.name << '\n';
    out << p2.hp << ' ' << p2.maxHP << '\n';
    out << turn << '\n';
}

bool GameManager::loadFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);

    QString p1Name   = in.readLine().trimmed();
    QString p1Line   = in.readLine();
    QString p2Name   = in.readLine().trimmed();
    QString p2Line   = in.readLine();
    QString turnLine = in.readLine().trimmed();

    if (p1Name.isEmpty() || p2Name.isEmpty() ||
        p1Line.isEmpty() || p2Line.isEmpty() || turnLine.isEmpty()) {
        return false;
    }

    auto parseHpLine = [](const QString& line, int& hp, int& maxHp, bool& ok) {
        ok = false;
        const QStringList parts = line.split(' ', Qt::SkipEmptyParts);
        if (parts.size() < 2) return;
        bool ok1 = false, ok2 = false;
        hp    = parts[0].toInt(&ok1);
        maxHp = parts[1].toInt(&ok2);
        ok = ok1 && ok2;
    };

    bool okHp1 = false, okHp2 = false, okTurn = false;
    parseHpLine(p1Line, p1.hp, p1.maxHP, okHp1);
    parseHpLine(p2Line, p2.hp, p2.maxHP, okHp2);
    int turnInt = turnLine.toInt(&okTurn);

    if (!okHp1 || !okHp2 || !okTurn) {
        return false;
    }

    p1.name = p1Name;
    p2.name = p2Name;
    turn    = turnInt;

    // Clamp HP to max
    p1.hp = std::clamp(p1.hp, 0, p1.maxHP);
    p2.hp = std::clamp(p2.hp, 0, p2.maxHP);

    return true;
}
