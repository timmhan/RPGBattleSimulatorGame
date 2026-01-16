
#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "characterselect.h"
#include "battle.h"
#include "Character.h"
#include "CharacterFactory.h"
#include "GameManager.h"

#include <QVector>
#include <QSet>
#include <QPushButton>
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QMessageBox>
#include <algorithm>

// ---------- Character factories ----------
namespace {

// Concrete factory instances with static lifetime
DudeFactory  g_dudeFactory;
OwletFactory g_owletFactory;
PinkFactory  g_pinkFactory;

// Registry of factories (pointers to base class)
QVector<CharacterFactory*> FACTORIES = {
    &g_dudeFactory,
    &g_owletFactory,
    &g_pinkFactory
};

// Create a character from selection index
character makeCharacter(int index)
{
    if (index < 0 || index >= FACTORIES.size()) {
        return {};  // default-constructed character (should never happen)
    }
    return FACTORIES[index]->create();
}

// Helper: build a full character from save data by matching factory name
bool buildCharacterFromSave(const QString& name, int hp, int maxHP, character& out)
{
    for (CharacterFactory* factory : FACTORIES) {
        if (factory->name() == name) {
            out       = factory->create();
            out.maxHP = maxHP;
            out.hp    = std::min(hp, maxHP);
            return true;
        }
    }
    return false;
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // START button (objectName: startButton)
    if (ui->startButton)
        connect(ui->startButton, &QPushButton::clicked,
                this, &MainWindow::startTwoPlayerGame);

    // LOAD button (objectName: loadButton)
    if (ui->loadButton)
        connect(ui->loadButton, &QPushButton::clicked,
                this, &MainWindow::loadSavedBattle);
}

MainWindow::~MainWindow()
{
    delete ui;
}

int MainWindow::pickCharacter(const QString& title, const QSet<int>& forbidden)
{
    characterselect dlg(this);
    dlg.setWindowTitle(title);
    dlg.setForbidden(forbidden);

    int chosen = -1;
    connect(&dlg, &characterselect::characterPicked,
            this, [&](int idx){ chosen = idx; });

    dlg.exec();    // modal
    return chosen; // -1 if canceled
}

void MainWindow::startTwoPlayerGame()
{
    const int p1Index = pickCharacter("Player 1 — choose your character");
    if (p1Index < 0) return;

    const int p2Index = pickCharacter("Player 2 — choose your character",
                                      QSet<int>{p1Index});
    if (p2Index < 0) return;

    // Use factories + Singleton to set up global game state
    GameManager& gm = GameManager::instance();
    gm.p1   = makeCharacter(p1Index);
    gm.p2   = makeCharacter(p2Index);
    gm.turn = 0; // P1 starts

    auto *bw = new battle(this);
    bw->setAttribute(Qt::WA_DeleteOnClose, true);

    // Load from the GameManager's state
    bw->loadFromSave(gm.p1, gm.p2, gm.turn);
    bw->show();
}

// ---------- Load from save file via GameManager (Singleton) ----------
void MainWindow::loadSavedBattle()
{
    GameManager& gm = GameManager::instance();

    if (!gm.loadFromFile()) {
        QMessageBox::warning(this, "Load Game",
                             "No saved game found or save file is corrupted.");
        return;
    }

    // gm.p1 and gm.p2 currently only have name + hp/maxHP
    // Use factories to restore moves + sprite based on the saved names
    character fullP1, fullP2;
    if (!buildCharacterFromSave(gm.p1.name, gm.p1.hp, gm.p1.maxHP, fullP1) ||
        !buildCharacterFromSave(gm.p2.name, gm.p2.hp, gm.p2.maxHP, fullP2)) {

        QMessageBox::warning(this, "Load Game",
                             "Saved characters are not recognized.");
        return;
    }

    gm.p1 = fullP1;
    gm.p2 = fullP2;

    auto *bw = new battle(this);
    bw->setAttribute(Qt::WA_DeleteOnClose, true);
    bw->loadFromSave(gm.p1, gm.p2, gm.turn);
    bw->show();
}




