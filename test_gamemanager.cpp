#include <gtest/gtest.h>
#include "GameManager.h"

#include <QFile>
#include <QTextStream>
#include <QIODevice>

TEST(GameManagerTest, LoadMissingFileReturnsFalse)
{
    GameManager &gm = GameManager::instance();
    // This file shouldn't exist
    bool ok = gm.loadFromFile("this_file_should_not_exist_12345.txt");
    EXPECT_FALSE(ok);
}

TEST(GameManagerTest, SaveAndLoadRoundTrip)
{
    GameManager &gm = GameManager::instance();

    // Set some state
    gm.p1.name   = "Dude Man";
    gm.p1.hp     = 80;
    gm.p1.maxHP  = 100;

    gm.p2.name   = "Owlet";
    gm.p2.hp     = 60;
    gm.p2.maxHP  = 120;

    gm.turn = 1;

    QString path = "test_save_roundtrip.txt";
    gm.saveToFile(path);

    // Overwrite current state with garbage
    gm.p1.name   = "XXX";
    gm.p1.hp     = 1;
    gm.p1.maxHP  = 1;

    gm.p2.name   = "YYY";
    gm.p2.hp     = 1;
    gm.p2.maxHP  = 1;

    gm.turn = 0;

    // Load back
    bool ok = gm.loadFromFile(path);
    EXPECT_TRUE(ok);

    EXPECT_EQ(gm.p1.name,  QString("Dude Man"));
    EXPECT_EQ(gm.p1.hp,    80);
    EXPECT_EQ(gm.p1.maxHP, 100);

    EXPECT_EQ(gm.p2.name,  QString("Owlet"));
    EXPECT_EQ(gm.p2.hp,    60);
    EXPECT_EQ(gm.p2.maxHP, 120);

    EXPECT_EQ(gm.turn, 1);
}

TEST(GameManagerTest, ClampHpAboveMaxOnLoad)
{
    GameManager &gm = GameManager::instance();

    // Manually write a fake save file with hp > maxHP
    QString path = "test_save_clamp.txt";
    QFile file(path);
    ASSERT_TRUE(file.open(QIODevice::WriteOnly | QIODevice::Text));
    QTextStream out(&file);

    out << "Dude Man\n";
    out << "200 100\n";     // hp 200, maxHP 100
    out << "Owlet\n";
    out << "50 120\n";
    out << "0\n";
    file.close();

    bool ok = gm.loadFromFile(path);
    EXPECT_TRUE(ok);

    EXPECT_EQ(gm.p1.maxHP, 100);
    EXPECT_EQ(gm.p1.hp,    100);   // should be clamped down
}
