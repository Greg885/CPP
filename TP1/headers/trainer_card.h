#ifndef TRAINER_CARD_H
#define TRAINER_CARD_H

#include "card.h"
#include "pokemon_card.h"
#include <string>
#include <vector>

class TrainerCard : public Card {
private:
    std::string trainerEffect;

public:
    TrainerCard(const std::string& name, const std::string& effect);

    std::string getTrainerEffect() const;
    void applyEffect(std::vector<PokemonCard*>& actionCards) const;
    void displayInfo() const override;
};

#endif