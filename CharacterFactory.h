#pragma once

#include "Character.h"
#include <QString>

// Base factory interface
class CharacterFactory {
public:
    virtual ~CharacterFactory() = default;

    // Create a fully-configured character
    virtual character create() const = 0;

    // For display / save-load name matching
    virtual QString name() const = 0;
};

// ---- Concrete factories ----

class DudeFactory : public CharacterFactory {
public:
    character create() const override {
        character c;
        c.name       = "Dude Man";
        c.maxHP      = 100;
        c.hp         = 100;
        c.moves      = {"Bean Punch", "Sling Coffee",
                   "Steam Dash", "Guard"};
        c.spritePath = ":/images/Dude_Monster/Dude_Monster.png";
        return c;
    }

    QString name() const override { return "Dude Man"; }
};

class OwletFactory : public CharacterFactory {
public:
    character create() const override {
        character c;
        c.name       = "Owlet";
        c.maxHP      = 120;
        c.hp         = 120;
        c.moves      = {"Feather Cut", "Night Hoot",
                   "Wing Guard", "Glare"};
        c.spritePath = ":/images/Owlet_Monster/Owlet_Monster.png";
        return c;
    }

    QString name() const override { return "Owlet"; }
};

class PinkFactory : public CharacterFactory {
public:
    character create() const override {
        character c;
        c.name       = "Pink Monster";
        c.maxHP      = 90;
        c.hp         = 90;
        c.moves      = {"Gel Slap", "Bubble Pop",
                   "Sugar Rush", "Stare"};
        c.spritePath = ":/images/Pink_Monster/Pink_Monster.png";
        return c;
    }

    QString name() const override { return "Pink Monster"; }
};
