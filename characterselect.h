#pragma once

#include <QDialog>
#include <QSet>
#include <QVector>

#include "Character.h"
#include "CharacterFactory.h"

namespace Ui {
class characterselect;
}

class characterselect : public QDialog
{
    Q_OBJECT

public:
    explicit characterselect(QWidget *parent = nullptr);
    ~characterselect();

signals:
    void characterPicked(int index, const character &c);

public slots:
    void setForbidden(const QSet<int> &blocked);

private:
    Ui::characterselect *ui;

    // Concrete factory instances live as members
    DudeFactory  dudeFactory_;
    OwletFactory owletFactory_;
    PinkFactory  pinkFactory_;

    // Non-owning pointers to the factories (for polymorphic access)
    QVector<CharacterFactory*> factories_;

    QSet<int> blocked_;

    void handlePick(int index);
    void updateButtons();
};
