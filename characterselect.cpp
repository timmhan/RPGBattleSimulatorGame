#include "characterselect.h"
#include "ui_characterselect.h"

#include <QPushButton>

characterselect::characterselect(QWidget *parent)
    : QDialog(parent),
    ui(new Ui::characterselect)
{
    ui->setupUi(this);

    // Fill pointer list with addresses of the concrete factories
    factories_.push_back(&dudeFactory_);
    factories_.push_back(&owletFactory_);
    factories_.push_back(&pinkFactory_);

    connect(ui->dudeBtn,  &QPushButton::clicked, this, [this]{ handlePick(0); });
    connect(ui->owletBtn, &QPushButton::clicked, this, [this]{ handlePick(1); });
    connect(ui->pinkBtn,  &QPushButton::clicked, this, [this]{ handlePick(2); });

    updateButtons();
}

characterselect::~characterselect()
{
    delete ui;
}

void characterselect::setForbidden(const QSet<int> &blocked)
{
    blocked_ = blocked;
    updateButtons();
}

void characterselect::updateButtons()
{
    if (ui->dudeBtn)
        ui->dudeBtn->setEnabled(!blocked_.contains(0));
    if (ui->owletBtn)
        ui->owletBtn->setEnabled(!blocked_.contains(1));
    if (ui->pinkBtn)
        ui->pinkBtn->setEnabled(!blocked_.contains(2));
}

void characterselect::handlePick(int index)
{
    if (blocked_.contains(index))
        return;
    if (index < 0 || index >= factories_.size())
        return;

    CharacterFactory *factory = factories_[index];
    character c = factory->create();   // FACTORY PATTERN USED HERE

    emit characterPicked(index, c);
    accept();
}
