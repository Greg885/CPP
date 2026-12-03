#ifndef POKEMON_CARD_H
#define POKEMON_CARD_H

#include "card.h"
#include <string>
#include <vector>
#include <tuple>

class PokemonCard : public Card {
private:
    std::string pokemonType;
    std::string familyName;
    int evolutionLevel;
    int maxHP;
    int hp;
    std::vector<std::tuple<int, int, std::string, int>> attacks;

public:
    PokemonCard(const std::string& name,
                const std::string& type,
                const std::string& family,
                int evoLevel,
                int maxHp,
                int attack0Cost, const std::string& attack0Desc, int attack0Dmg,
                int attack1Cost, const std::string& attack1Desc, int attack1Dmg);

    void addEnergy();
    void heal();
    void takeDamage(int dmg);
    bool isAlive() const;

    std::string getAttackDescription(int attackIndex) const;
    int getHP() const;
    int getMaxHP() const;
    int getAttackDamage(int attackIndex) const;
    int getAttackCost(int attackIndex) const;
    int getAttackCurrentEnergy(int attackIndex) const;
    int getAttacksCount() const;

    void displayInfo() const override;
};

#endif