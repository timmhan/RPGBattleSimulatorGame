
#include "battle.h"
#include "ui_battle.h"

#include <QPixmap>
#include <QPushButton>
#include <QProgressBar>
#include <QMessageBox>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <algorithm>

#include "GameManager.h"

// helper: put up to 4 move names on buttons
static void setMovesFor(QPushButton* b1, QPushButton* b2, QPushButton* b3, QPushButton* b4,
                        const QVector<QString>& moves)
{
    auto setBtn = [&](QPushButton* b, int i){
        if (!b) return;
        if (i < moves.size()) { b->setText(moves[i]); b->setEnabled(true); }
        else                  { b->setText("-");      b->setEnabled(false); }
    };
    setBtn(b1, 0); setBtn(b2, 1); setBtn(b3, 2); setBtn(b4, 3);
}

battle::battle(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::battle)
{
    ui->setupUi(this);

    // scale sprites nicely
    if (ui->p1Sprite) { ui->p1Sprite->setScaledContents(true); ui->p1Sprite->setMinimumSize(256,256); }
    if (ui->p2Sprite) { ui->p2Sprite->setScaledContents(true); ui->p2Sprite->setMinimumSize(256,256); }

    // ensure hp bars render
    if (ui->p1Hp) { ui->p1Hp->setRange(0,100); ui->p1Hp->setValue(100); }
    if (ui->p2Hp) { ui->p2Hp->setRange(0,100); ui->p2Hp->setValue(100); }

    // move buttons: route with index
    connect(ui->p1Move1, &QPushButton::clicked, this, [this]{ onMoveClicked(0); });
    connect(ui->p1Move2, &QPushButton::clicked, this, [this]{ onMoveClicked(1); });
    connect(ui->p1Move3, &QPushButton::clicked, this, [this]{ onMoveClicked(2); });
    connect(ui->p1Move4, &QPushButton::clicked, this, [this]{ onMoveClicked(3); });

    // Save / Exit buttons (objectNames: saveButton, exitButton)
    if (ui->saveGame) {
        connect(ui->saveGame, &QPushButton::clicked,
                this, &battle::handleSaveClicked);
    }
    if (ui->exitGame) {
        connect(ui->exitGame, &QPushButton::clicked,
                this, &battle::handleExitClicked);
    }
}

battle::~battle()
{
    delete ui;
}

// ---------- load / refresh visuals ----------
void battle::loadP1(const character& c)
{
    p1_ = c;
    p1_.hp = std::min(p1_.hp, p1_.maxHP);
    if (p1_.hp <= 0) p1_.hp = p1_.maxHP;
    refreshP1();
    showCurrentMoves();
}

void battle::loadP2(const character& c)
{
    p2_ = c;
    p2_.hp = std::min(p2_.hp, p2_.maxHP);
    if (p2_.hp <= 0) p2_.hp = p2_.maxHP;
    refreshP2();
    showCurrentMoves();
}

// Used for both new games and loaded games
void battle::loadFromSave(const character& p1, const character& p2, int turnInt)
{
    p1_ = p1;
    p2_ = p2;
    gameOver_  = false;
    p1Guard_   = false;
    p2Guard_   = false;

    clampAndSyncHP();

    turn_ = (turnInt == 0) ? Turn::P1 : Turn::P2;
    showCurrentMoves();
}

void battle::refreshP1()
{
    if (ui->p1Hp) {
        ui->p1Hp->setMaximum(p1_.maxHP);
        ui->p1Hp->setValue(p1_.hp);
    }
    if (ui->p1Sprite) {
        QPixmap pm(p1_.spritePath);
        ui->p1Sprite->setPixmap(pm.scaled(256,256,Qt::KeepAspectRatio,Qt::SmoothTransformation));
    }
}

void battle::refreshP2()
{
    if (ui->p2Hp) {
        ui->p2Hp->setMaximum(p2_.maxHP);
        ui->p2Hp->setValue(p2_.hp);
    }
    if (ui->p2Sprite) {
        QPixmap pm(p2_.spritePath);
        ui->p2Sprite->setPixmap(pm.scaled(256,256,Qt::KeepAspectRatio,Qt::SmoothTransformation));
    }
}

// ---------- turn ui ----------
void battle::showCurrentMoves()
{
    if (gameOver_) {
        setButtonsEnabled(false);
        return;
    }
    setButtonsEnabled(true);

    if (turn_ == Turn::P1) {
        setMovesFor(ui->p1Move1, ui->p1Move2, ui->p1Move3, ui->p1Move4, p1_.moves);
    } else {
        setMovesFor(ui->p1Move1, ui->p1Move2, ui->p1Move3, ui->p1Move4, p2_.moves);
    }
}

void battle::setButtonsEnabled(bool on)
{
    if (ui->p1Move1) ui->p1Move1->setEnabled(on);
    if (ui->p1Move2) ui->p1Move2->setEnabled(on);
    if (ui->p1Move3) ui->p1Move3->setEnabled(on);
    if (ui->p1Move4) ui->p1Move4->setEnabled(on);

    if (ui->saveGame) ui->saveGame->setEnabled(on && !gameOver_);
    if (ui->exitGame) ui->exitGame->setEnabled(true);
}

void battle::onMoveClicked(int idx)
{
    if (gameOver_) return;

    if (turn_ == Turn::P1) {
        doMove_P1(idx);
    } else {
        doMove_P2(idx);
    }

    clampAndSyncHP();
    checkKO();
    if (!gameOver_) endTurn();
}

// ---------- core logic ----------
/*
    Move mapping:
      0: light attack  (12 dmg)
      1: heavy attack  (18 dmg)
      2: Guard         (next hit taken is halved)
      3: Heal          (+10 hp, cap at max)
*/

void battle::doMove_P1(int idx)
{
    switch (idx) {
    case 0: applyAttack(12, p2Guard_, p2_); break;
    case 1: applyAttack(18, p2Guard_, p2_); break;
    case 2: p1Guard_ = true; break;
    case 3: p1_.hp = std::min(p1_.hp + 10, p1_.maxHP); break;
    default: break;
    }
}

void battle::doMove_P2(int idx)
{
    switch (idx) {
    case 0: applyAttack(12, p1Guard_, p1_); break;
    case 1: applyAttack(18, p1Guard_, p1_); break;
    case 2: p2Guard_ = true; break;
    case 3: p2_.hp = std::min(p2_.hp + 10, p2_.maxHP); break;
    default: break;
    }
}

int battle::applyAttack(int rawDamage, bool& targetGuardFlag, character& target)
{
    int dmg = rawDamage;
    if (targetGuardFlag) {
        dmg = (dmg + 1) / 2;
        targetGuardFlag = false;
    }
    target.hp = std::max(0, target.hp - dmg);
    return dmg;
}

void battle::clampAndSyncHP()
{
    p1_.hp = std::clamp(p1_.hp, 0, p1_.maxHP);
    p2_.hp = std::clamp(p2_.hp, 0, p2_.maxHP);
    refreshP1();
    refreshP2();
}

void battle::endTurn()
{
    turn_ = (turn_ == Turn::P1) ? Turn::P2 : Turn::P1;
    showCurrentMoves();
}

void battle::checkKO()
{
    if (p1_.hp <= 0 || p2_.hp <= 0) {
        gameOver_ = true;
        setButtonsEnabled(false);
        const QString winner =
            (p1_.hp <= 0 && p2_.hp <= 0) ? "It's a draw!"
            : (p1_.hp <= 0)                ? (p2_.name + " wins!")
                                         : (p1_.name + " wins!");

        QMessageBox::information(this, "Battle Over", winner);
        close();
    }
}

// ---------- Save / Exit buttons ----------

void battle::handleSaveClicked()
{
    if (gameOver_) {
        QMessageBox::information(this, "Save Game",
                                 "Cannot save after the battle is over.");
        return;
    }

    // Push current state into the Singleton
    GameManager& gm = GameManager::instance();
    gm.p1 = p1_;
    gm.p2 = p2_;
    gm.turn = (turn_ == Turn::P1) ? 0 : 1;

    gm.saveToFile();
    QMessageBox::information(this, "Save Game",
                             "Game saved successfully.");
}

void battle::handleExitClicked()
{
    auto reply = QMessageBox::question(
        this,
        "Exit Battle",
        "Exit to main menu?\nAny unsaved progress will be lost.",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        close();
    }
}

