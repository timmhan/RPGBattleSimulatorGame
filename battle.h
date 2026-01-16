

#pragma once
#include <QDialog>
#include "Character.h"

namespace Ui { class battle; }

class battle : public QDialog {
    Q_OBJECT
public:
    explicit battle(QWidget *parent = nullptr);
    ~battle();

    void loadP1(const character& c);
    void loadP2(const character& c);

    // NEW: load from a save file (both players + whose turn)
    void loadFromSave(const character& p1, const character& p2, int turnInt);

private slots:
    // Save / Exit button handlers
    void handleSaveClicked();
    void handleExitClicked();

private:
    Ui::battle *ui;

    character p1_;
    character p2_;

    enum class Turn { P1, P2 };
    Turn turn_ = Turn::P1;

    bool p1Guard_ = false;
    bool p2Guard_ = false;
    bool gameOver_ = false;

    // UI helpers
    void refreshP1();
    void refreshP2();
    void showCurrentMoves();

    // Game helpers
    void onMoveClicked(int idx);
    void doMove_P1(int idx);
    void doMove_P2(int idx);
    int  applyAttack(int rawDamage, bool& targetGuardFlag, character& target);
    void clampAndSyncHP();
    void endTurn();
    void checkKO();
    void setButtonsEnabled(bool on);
};

