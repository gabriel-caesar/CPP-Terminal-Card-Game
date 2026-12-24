#include <string>
#include "Card.h"
#include <iostream>

// Constructor
Card::Card(
  std::string instance_name, 
  int card_mana_cost, 
  int card_attack, 
  int card_hp,
  std::string instance_type,
  int i_id
) {
  card_name = instance_name;
  mana_cost = card_mana_cost;
  attack = card_attack;
  hp = card_hp;
  max_hp = hp;
  card_type = instance_type;
  instance_id = i_id;
  tapped = 0;
};
 
/// @brief Buffs the card to receive attack and health bonuses, however some buffs tune down the attack to gain more health or vice-versa.
/// @param buff_card The card offering the buff.
void Card::buff(Card buff_card) {
  if (buff_card.attack > 0) 
    attack += buff_card.attack;
  if (buff_card.hp != 0)
    hp += buff_card.hp;
}

/// @brief Controls the damage taken to the card's health.
/// @param amount Damage amount.
/// @return Returns if the card died or not.
int Card::take_damage(int amount) {
  if (amount < 0) amount = -amount; // Switching the amount's signal if it is negative
  hp -= amount;
  if (hp <= 0)
    return 1;
  return 0;
}

/// @brief Heals the target card.
/// @param amount Amount healed.
void Card::heal(int amount) {
  hp += amount;
}