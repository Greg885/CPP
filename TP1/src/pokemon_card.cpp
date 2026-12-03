#include "headers/pokemon_card.h"
#include <iostream>
#include <tuple>

PokemonCard::PokemonCard(const std::string& name,
                         const std::string& type,
                         const std::string& family,
                         int evoLevel,
                         int maxHp,
                         int attack0Cost, const std::string& attack0Desc, int attack0Dmg,
                         int attack1Cost, const std::string& attack1Desc, int attack1Dmg)
    : Card(name), pokemonType(type), familyName(family), evolutionLevel(evoLevel), maxHP(maxHp), hp(maxHp) {
    attacks.push_back(std::make_tuple(attack0Cost, 0, attack0Desc, attack0Dmg));
    attacks.push_back(std::make_tuple(attack1Cost, 0, attack1Desc, attack1Dmg));
}

void PokemonCard::addEnergy() {
    for (auto& attack : attacks) {
        std::get<1>(attack) += 1;
    }
}

void PokemonCard::heal() {
    hp = maxHP;
}

void PokemonCard::takeDamage(int dmg) {
    hp -= dmg;
    if (hp < 0) {
        hp = 0;
    }
}

bool PokemonCard::isAlive() const {
    return hp > 0;
}

int PokemonCard::getHP() const { return hp; }
int PokemonCard::getMaxHP() const { return maxHP; }

std::string PokemonCard::getAttackDescription(int attackIndex) const {
    return std::get<2>(attacks[attackIndex]);
}

int PokemonCard::getAttackDamage(int attackIndex) const {
    return std::get<3>(attacks[attackIndex]);
}

int PokemonCard::getAttackCost(int attackIndex) const {
    return std::get<0>(attacks[attackIndex]);
}

int PokemonCard::getAttackCurrentEnergy(int attackIndex) const {
    return std::get<1>(attacks[attackIndex]);
}

int PokemonCard::getAttacksCount() const {
    return static_cast<int>(attacks.size());
}

void PokemonCard::displayInfo() const {
    std::cout << "Pokemon Card - Name: " << cardName
              << ", Type: " << pokemonType
              << ", Evolution Level: " << evolutionLevel
              << " of the family \"" << familyName
              << ", HP: " << hp << "\"" << std::endl;
    std::cout << "Attacks:" << std::endl;
    for (size_t i = 0; i < attacks.size(); ++i) {
        std::cout << "Attack #" << i << ":" << std::endl;
        std::cout << "Attack cost: " << std::get<0>(attacks[i]) << std::endl;
        std::cout << "Attack current energy storage: " << std::get<1>(attacks[i]) << std::endl;
        std::cout << "Attack description: " << std::get<2>(attacks[i]) << std::endl;
        std::cout << "Attack damage: " << std::get<3>(attacks[i]) << std::endl;
    }
}