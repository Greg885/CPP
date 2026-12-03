#include "headers/player.h"
#include "headers/energy_card.h"
#include "headers/trainer_card.h"
#include <iostream>

Player::Player(const std::string& name) : playerName(name) {}

Player::~Player() {
    for (Card* card : benchCards) {
        delete card;
    }
    for (PokemonCard* pokemon : actionCards) {
        delete pokemon;
    }
}

void Player::addCardToBench(Card* card) {
    benchCards.push_back(card);
}

void Player::activatePokemonCard(int benchIndex) {
    if (benchIndex < 0 || benchIndex >= static_cast<int>(benchCards.size())) return;

    PokemonCard* pokemon = dynamic_cast<PokemonCard*>(benchCards[benchIndex]);
    if (pokemon != nullptr) {
        std::cout << playerName << " is activating a Pokemon Card: " << pokemon->getCardName() << std::endl;
        actionCards.push_back(pokemon);
        benchCards.erase(benchCards.begin() + benchIndex);
    }
}

void Player::attachEnergyCard(int benchIndex, int actionIndex) {
    if (benchIndex < 0 || benchIndex >= static_cast<int>(benchCards.size())) return;
    if (actionIndex < 0 || actionIndex >= static_cast<int>(actionCards.size())) return;

    EnergyCard* energy = dynamic_cast<EnergyCard*>(benchCards[benchIndex]);
    if (energy != nullptr) {
        PokemonCard* targetPokemon = actionCards[actionIndex];
        std::cout << playerName << " is attaching Energy Card of type "
                  << energy->getEnergyType() << " to the Pokemon "
                  << targetPokemon->getCardName() << std::endl;

        targetPokemon->addEnergy();
        delete energy;
        benchCards.erase(benchCards.begin() + benchIndex);
    }
}

void Player::displayBench() const {
    std::cout << "Bench cards for Player " << playerName << ":" << std::endl;
    for (const Card* card : benchCards) {
        card->displayInfo();
    }
}

void Player::displayAction() const {
    std::cout << "Action cards for Player " << playerName << ":" << std::endl;
    for (const PokemonCard* pokemon : actionCards) {
        pokemon->displayInfo();
    }
}

void Player::attack(int myActionIndex, int attackIndex, Player& opponent, int opponentActionIndex) {
    if (myActionIndex < 0 || myActionIndex >= static_cast<int>(actionCards.size())) return;
    if (opponentActionIndex < 0 || opponentActionIndex >= static_cast<int>(opponent.actionCards.size())) return;

    PokemonCard* attacker = actionCards[myActionIndex];
    PokemonCard* defender = opponent.actionCards[opponentActionIndex];

    if (attackIndex < 0 || attackIndex >= attacker->getAttacksCount()) return;

    // Vérification du coût en énergie
    if (attacker->getAttackCurrentEnergy(attackIndex) < attacker->getAttackCost(attackIndex)) {
        std::cout << "Not enough energy to perform this attack." << std::endl;
        return;
    }

    int dmg = attacker->getAttackDamage(attackIndex);
    std::cout << playerName << " attacking " << opponent.playerName << "'s Pokemon "
              << defender->getCardName() << " with the Pokemon "
              << attacker->getCardName() << " with its attack: "
              << attacker->getAttackDescription(attackIndex) << std::endl;

    std::cout << "Reducing " << dmg << " from " << opponent.playerName << "'s Pokemon's HP" << std::endl;
    defender->takeDamage(dmg);

    if (defender->isAlive()) {
        std::cout << "Pokemon " << defender->getCardName() << " is still alive" << std::endl;
    } else {
        std::cout << "Pokemon " << defender->getCardName() << " is dead" << std::endl;
        delete defender;
        opponent.actionCards.erase(opponent.actionCards.begin() + opponentActionIndex);
    }
}

void Player::useTrainer(int benchIndex) {
    if (benchIndex < 0 || benchIndex >= static_cast<int>(benchCards.size())) return;

    TrainerCard* trainer = dynamic_cast<TrainerCard*>(benchCards[benchIndex]);
    if (trainer != nullptr) {
        std::cout << playerName << " is using the Trainer Card to \""
                  << trainer->getTrainerEffect() << "\"" << std::endl;
        trainer->applyEffect(actionCards);
        delete trainer;
        benchCards.erase(benchCards.begin() + benchIndex);
    }
}