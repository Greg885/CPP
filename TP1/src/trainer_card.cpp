#include "headers/trainer_card.h"
#include <iostream>

TrainerCard::TrainerCard(const std::string& name, const std::string& effect)
    : Card(name), trainerEffect(effect) {}

std::string TrainerCard::getTrainerEffect() const {
    return trainerEffect;
}

void TrainerCard::applyEffect(std::vector<PokemonCard*>& actionCards) const {
    if (trainerEffect == "heal all your action pokemon") {
        for (PokemonCard* pokemon : actionCards) {
            if (pokemon != nullptr) {
                pokemon->heal();
            }
        }
    }
}

void TrainerCard::displayInfo() const {
    std::cout << "Trainer Card - Name: " << cardName
              << ", Effect: " << trainerEffect << std::endl;
}