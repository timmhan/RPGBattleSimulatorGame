#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "CharacterFactory.h"

using ::testing::Return;

// Normal tests on your real concrete factories
TEST(CharacterFactoryTest, DudeFactoryCreatesCorrectCharacter)
{
    DudeFactory factory;
    character c = factory.create();

    EXPECT_EQ(c.name, QString("Dude Man"));
    EXPECT_EQ(c.maxHP, 100);
    EXPECT_EQ(c.hp,    100);
    EXPECT_EQ(c.spritePath, QString(":/images/Dude_Monster/Dude_Monster.png"));
    EXPECT_FALSE(c.moves.isEmpty());
}

TEST(CharacterFactoryTest, OwletFactoryCreatesCorrectCharacter)
{
    OwletFactory factory;
    character c = factory.create();

    EXPECT_EQ(c.name, QString("Owlet"));
    EXPECT_EQ(c.maxHP, 120);
    EXPECT_EQ(c.hp,    120);
    EXPECT_EQ(c.spritePath, QString(":/images/Owlet_Monster/Owlet_Monster.png"));
}

// ---- Google Mock example ----

// Mock version of CharacterFactory just for testing
class MockCharacterFactory : public CharacterFactory {
public:
    MOCK_METHOD(character, create, (), (const, override));
    MOCK_METHOD(QString, name, (), (const, override));
};

// A tiny helper function that uses a factory.
// This gives us something concrete to put EXPECT_CALL on.
static character buildCharacterWithFactory(const CharacterFactory &factory)
{
    return factory.create();
}

TEST(CharacterFactoryMockTest, UsesFactoryCreateExactlyOnce)
{
    MockCharacterFactory mock;

    character fake;
    fake.name = "Test Char";

    EXPECT_CALL(mock, create())
        .Times(1)
        .WillOnce(Return(fake));

    character c = buildCharacterWithFactory(mock);
    EXPECT_EQ(c.name, QString("Test Char"));
}
