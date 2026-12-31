#pragma once

#include <string>
#include "../utils.h"
#include "Card.h"

class Card {
  // Publicly accessible in the class
  public:
    // Properties
    std::string card_name;
    std::string card_type;
    int instance_id;
    int mana_cost;
    int attack;
    int tapped;
    int hp;
    int max_hp;

    // Used to show what a battlefield creature is affected by
    std::vector<Modifier> modifiers;

    // Constructor
    Card(
      std::string instance_name, 
      int card_mana_cost, 
      int card_attack, 
      int card_hp, 
      std::string instance_type,
      int i_id
    );

    // Functions
    void buff(Card buff_card);
    int take_damage(int amount);
    void heal(int amount);
};