#include "Competitor.h"
#include <format>

Competitor::Competitor(std::string player_name) {
  name = player_name;
  deck = Deck();
  health = 200;
  mana = 100;
  battlefield = {};
  graveyard = {};
  hands = {};
}

void Competitor::feed_deck() {
  deck.create_deck();
}

void Competitor::heal(int amount) {
  health += amount;
}

Card Competitor::search_hands_card(int id) {
  Card found_card = Card("null", 0, 0, 0, "null", 0);

  for (int i = 0; i < hands.size(); i++) {
    if (hands[i].instance_id == id) {
      found_card = hands[i];
      break;
    }
  }
  return found_card;
}

Card Competitor::get_hands_card_by_type(std::string card_type, std::vector<Card> hands_copy) {
  Card card_to_summon("null", 0, 0, 0, "null", 0);

  if (card_type == "Creature") {

    for (const Card& c : hands_copy) {
      // Check if any card of the desired type exists within hands
      if (c.card_type == card_type && c.card_name == "null")
        card_to_summon = c; // Reassign null card to the first creature found
      
      // Compare if the current card is the strongest, otherwise reassign it
      if (c.attack > card_to_summon.attack && c.card_type == card_type) {
        card_to_summon = c;
      }

    }

  } else if (card_type == "Spell") {
    for (const Card& c : hands_copy) {
      // Check if any card of the desired type exists within hands
      if (c.card_type == card_type && c.card_name == "null")
        card_to_summon = c;

      // If no card of the desired type was found, 
      // the function skips any useless checks.
      if (card_to_summon.card_name != "null") {
        if (stance == "Defensive") { // Look for healing spells
          for (const Card& c : hands_copy) {
            if (c.hp > 0 && c.hp > card_to_summon.hp && c.card_type == card_type)
              card_to_summon = c;
          }
          
        } else if (stance == "Aggresive") { // Look for damage spells
          for (const Card& c : hands_copy) {
            if (c.attack > 0 && c.attack > card_to_summon.attack && c.card_type == card_type)
              card_to_summon = c;
          }
  
        }
      }
      
    }

    
  } else if (card_type == "Buff") {

  } else { // Debuff
    
  }


  // Finally, check if there is enough mana to summon the card
  if (card_to_summon.card_name != "null") {
    int result = mana - card_to_summon.mana_cost;
    
    if (result <= 0) {

      // Filtering the card that can't be put down due to insufficient mana
      std::vector<Card> updated_hands;
      for (const Card& c : hands_copy) {
        if (c.instance_id != card_to_summon.instance_id)
          updated_hands.push_back(c);
      }

      // Recursively function call with the new version of the hands vector
      return get_hands_card_by_type(card_type, updated_hands);
    }

  }

  return card_to_summon;
}

/// @brief Runs a check for whether a card is summonable or not. If it is, puts the desired card down.
/// @param card_obj The card to be put down.
/// @param arr_name Name of the vector to put the card down from.
/// @return Returns a signal telling the program if the action was successful or not. 
/// @return If not, the player didn't have enough mana (this check doesn't matter for the bot).
int Competitor::put_card_down(Card card_obj, std::string arr_name) {

  // Find the card index
  int card_index = find_card_index(card_obj, arr_name);

  int result = handle_mana(card_obj.mana_cost);
  if (result != mana)
    return 0;

  // Takes the card_obj from the player.hands
  // and moves it to player.battlefield
  hands.erase(hands.begin() + card_index);
  battlefield.push_back(card_obj);

  return 1;

}

/// @brief Discards the desired creature from the battlefield.
/// @param card_obj Card object instance.
void Competitor::discard_creature(Card &card_obj) {
  int card_index = find_card_index(card_obj, "battlefield");
  battlefield.erase(battlefield.begin() + card_index);
}


/// @brief Finds the index of a card inside of the given vector with `arr_name`.
/// @param card_obj Card object instance.
/// @param arr_name "hands", "Deck" or "battlefield".
/// @return Returns the card index or 0.
int Competitor::find_card_index(Card card_obj, std::string arr_name) {
  int card_index = 0;
  std::vector<Card> arr = arr_name == "hands" ? hands : arr_name == "Deck" ? deck.cards : battlefield;

  for (int i = 0; i < arr.size(); i++) {
    if (arr[i].instance_id == card_obj.instance_id)
      card_index = i;
  }
  return card_index;
}

/// @brief Show all cards from the given `src`.
/// @param src Either the competitor's hand or battlefield.
/// @param color What color should the card properties be.
void Competitor::show_cards_list(std::string src, int color) {
  std::vector<Card> iterator = src == "hands" ? hands : battlefield;

  // Yellow color for player's cards, red for bot's cards
  std::string stat_color = color ? "\033[1;33m" : "\033[1;31m";

  for (int i = 0; i < iterator.size(); i++) {
    if (src == "hands") {
      std::cout << i + 1 << ". " 
           << std::format("{}Name: \033[0m", stat_color) << iterator[i].card_name << " " 
           << std::format("{}Type: \033[0m", stat_color) << iterator[i].card_type << " "
           << std::format("{}Cost: \033[0m", stat_color) << iterator[i].mana_cost << std::endl;
    } else {
      std::cout << i + 1 << ". " 
           << std::format("{}Name: \033[0m", stat_color) << iterator[i].card_name << " " 
           << std::format("{}Attack: \033[0m", stat_color) << iterator[i].attack << " "
           << std::format("{}Health: \033[0m", stat_color) << iterator[i].hp << " "
           << std::format("{}Type: \033[0m", stat_color) << iterator[i].card_type << std::endl;
    }
  }
}

/// @brief Checks if the mana cost provided is affordable.
/// @param card_mana_cost Card mana value.
/// @return Returns the competitor's current mana value if the card is affordable to put down,
/// @return otherwise it returns the difference between the cost and the current mana.
int Competitor::handle_mana(int card_mana_cost) {
  int result = mana - card_mana_cost;

  if (result < 0) {
    return result;
  } else {
    mana -= card_mana_cost;
    return mana;
  }

}

void Competitor::bot_summoning_phase() {
  
  switch (card_sickness) {
    case 0: {
      Card card_to_summon = get_hands_card_by_type("Creature", hands);
      if (card_to_summon.card_name == "null") {
        card_sickness++;
        return bot_summoning_phase();
      } else {
        
        std::cout 
          << std::format("\n\n\033[1;31m{0} summons \033[1;33m{1}\033[0m", name, card_to_summon.card_name) 
          << std::endl;

        put_card_down(card_to_summon, "hands");

        std::cout 
          << std::format(
            "\033[1;31m{0}\033[0m says: {1}   ", name,
            summon_card_lines[randint(0, summon_card_lines.size() - 1)]
          ) 
          << std::endl;
        run_load_animation(ANIMATION_INTERVAL + 30);
        // Recursively call the function again
      }

      break;
    }

    case 1:
      // spell
      break;
    case 2:
      // buff
      break;
    case 3:
      // debuff
      break;
    default:
      break;
  }
}

/// @brief Controls the damage taken to the competitor's health.
/// @param amount Damage amount.
/// @return Returns if the competitor died or not.
int Competitor::take_damage(int amount) {
  if (amount < 0) amount = -amount; // Switching the amount's signal if it is negative
  health -= amount;
  if (health <= 0)
    return 1;
  return 0;

}

/// @brief Erases the card object from the competitor's battlefield.
/// @param card_obj Card object instance.
void Competitor::kill_card(Card card_obj) {
  // Find the card index
  int card_index = find_card_index(card_obj, "battlefield");

  // Remove the card from the battlefield and erase it
  battlefield.erase(battlefield.begin() + card_index);
}

/// @brief Sacrificing a creature means to earn mana equal to the max hp of `card_obj`. Although the competitor earns mana, the cost of the sacrifice is to suffer from about twenty percent of the `card_obj`'s attack on the competitor's own health. This function will also handle erasing `card_obj` from `battlefield`.
/// @param card_obj Card object instance.
/// @param fight_back_value About twenty percent of the `card_obj` attack value.
void Competitor::sacrifice(Card card_obj, int fight_back_value) {
  health -= fight_back_value; // Pays the sacrifice price
  mana += card_obj.max_hp; // Gains mana for the value of the creature max health points

  // Removes the sacrificed creature from the player's battlefield
  int card_index = find_card_index(card_obj, "battlefield");
  battlefield.erase(battlefield.begin() + card_index);
}

void Competitor::bot_defense_phase(std::vector<Card*> defenders_arr, Competitor &player) {
  
  // Base condition | if there aren't attackers to defend against
  if (player.get_tapped_cards().empty()) 
    return;

  // Assign the attacker 
  Card *attacker = player.get_tapped_cards()[0]; 

  // If there are any defendants left
  if (defenders_arr.size() > 0) {
    int defender_index = 0;
    Card *defender = defenders_arr[defender_index];

    // If the defender chosen will die from the attack, but the role can be
    // reassigned to another creature possibly more resistant, do so
    if (defender->hp - attacker->attack <= 0 && defenders_arr.size() > 1) {
      // Filter the defenders array from the weak card
      std::vector<Card*> filtered_arr;
      for (Card *c : defenders_arr)
        if (c->instance_id != defender->instance_id)
          filtered_arr.push_back(c);
      
      return bot_defense_phase(filtered_arr, player); // Recursion call
    } else { // Clash with the assigned defender
      std::cout << std::format("\n\n\033[1;31m{0}\033[0m chose \033[1;41m{1}\033[0m to defend against \033[1;32m{2}\033[0m",
      name, defender->card_name, attacker->card_name) << std::endl;

      std::cout << std::format("\n\033[1;32m{0}\033[0m attacks: \033[1;33m{1} - {2}\033[0m = \033[31m{3}\033[0m   ",
      attacker->card_name, defender->hp, attacker->attack, defender->hp - attacker->attack);
      run_load_animation(ANIMATION_INTERVAL + 30);
      std::cout << std::endl;

      std::cout << std::format("\033[1;31m{0}\033[0m defends: \033[1;33m{1} - {2}\033[0m = \033[31m{3}\033[0m   ",
      defender->card_name, attacker->hp, defender->attack, attacker->hp - defender->attack);
      run_load_animation(ANIMATION_INTERVAL + 30);
      std::cout << std::endl;

      // Damage calculations
      int d_died = defender->take_damage(attacker->attack);
      int a_died = attacker->take_damage(defender->attack);

      // If the defender dies
      if (d_died) {
        std::cout << format("\n\033[1;31m{} dies...\033[0m", defender->card_name) << std::endl;
        discard_creature(*defender);
      }
      
      // If the attacker dies
      if (a_died) {
        std::cout << format("\033[1;32m{} dies...\033[0m", attacker->card_name) << std::endl;
        player.discard_creature(*attacker);
      } 

      // Clear the current defender from the defender array
      defenders_arr.erase(defenders_arr.begin() + defender_index);

    }
  } else {
    // Take damage on life
    std::cout << std::format("\n\n\033[1;31m{0}\033[0m chose his bare skin and armor to defend against \033[1;32m{1}\033[0m",
    name, attacker->card_name) << std::endl;

    std::cout << std::format("\033[1;32m{0}\033[0m attacks: \033[1;33m{1} - {2}\033[0m = \033[31m{3}\033[0m   ",
    attacker->card_name, health, attacker->attack, health - attacker->attack);
    run_load_animation(ANIMATION_INTERVAL + 30);
    int bot_died = take_damage(attacker->attack);
    if (bot_died) std::cout << format("\033[1;31m{}\033[0m died...", name);
  }
      
  // Untap the most recent attacker so the other attackers are handled next recursive call
  attacker->tapped = 0;

  return bot_defense_phase(defenders_arr, player); // Recursion call

  
}

/// @brief After `begin_turn()` has been called from the main program, this function untaps all cards from the competitor's battlefield that were previously tapped last turn.
void Competitor::untap_battlefield_cards() {
  for (Card &c : battlefield)
    if (c.tapped)
      c.tapped = 0;
}

/// @brief Get card pointers from the competitor's `battlefield`.
/// @return Card pointers vector.
std::vector<Card*> Competitor::get_tapped_cards() {
  std::vector<Card*> tapped_cards;

  for (Card &c : battlefield)
    if (c.tapped)
      tapped_cards.push_back(&c);

  return tapped_cards;
}

/// @brief Tap all cards in the competitor's `battlefield` by turning `tapped` to 1.
void Competitor::tap_all_cards() {
  for (Card &c : battlefield) 
  if (!c.tapped) c.tapped = 1;
}

/// @brief Untap all cards in the competitor's `battlefield` by turning `tapped` to 0.
  void Competitor::untap_all_cards() {
  for (Card &c : battlefield) 
    if (c.tapped) c.tapped = 0;
  
}

/// @brief Sacrifices all cards in the competitor's `battlefield` in exchange of mana.
/// @return Returns the total amount of mana gained from the sacrifices.
int Competitor::sacrifice_all_cards() {
  int total_mana_gained = 0;
  for (Card &c : battlefield) {
    total_mana_gained += c.max_hp;
    sacrifice(c, c.attack * 0.2);
  }

  return total_mana_gained;
}
