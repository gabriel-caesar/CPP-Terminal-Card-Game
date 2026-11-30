#include <string>
#include "Card.h"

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
  card_type = instance_type;
  instance_id = i_id;
};