

#pragma once

#include <QMainWindow>
#include <QSet>

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void startTwoPlayerGame();   // Start → P1 → P2 → Battle
    void loadSavedBattle();      // Load saved battle from file

private:
    int pickCharacter(const QString& title, const QSet<int>& forbidden = {});

    Ui::MainWindow *ui;
};
