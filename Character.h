
#pragma once
#include <QString>
#include <QVector>

struct character {
    QString name;
    int     maxHP = 100;
    int     hp    = 100;
    QVector<QString> moves;     // 1..4 move names
    QString spritePath;         // e.g. " :/sprites/dude.png "
};
