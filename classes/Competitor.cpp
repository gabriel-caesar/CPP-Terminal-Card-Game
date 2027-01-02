#include "Competitor.h"
#include <cmath>
#include <format>
#include <iomanip>
#include <regex>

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

/// @brief Sorts all `hands` cards by their attack value in descending order.
void Competitor::sort_hand_cards() {
  for (int i = 0; i < hands.size(); i++) {
    for (int j = 0; j < hands.size() - i - 1; j++) {
      if (hands[j].attack < hands[j+1].attack) {
        Card temp = hands[j];
        hands[j] = hands[j+1];
        hands[j+1] = temp;
      }
    }
  }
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

  // ======================== SEARCH FOR THE STRONGEST CREATURE/SPELL ========================
  if (card_type == "Creature" || card_type == "Spell") {

    // If bot's battlefield is full
    if (card_type == "Creature" && battlefield.size() == 5) {
      return card_to_summon;
    }
      
    for (const Card& c : hands_copy) {
      // Check if any card of the desired type exists within hands
      if (c.card_type == card_type && c.card_name == "null")
        card_to_summon = c; // Reassign null card to the first creature found
      
      // Compare if the current card is the strongest, otherwise reassign it
      else if (c.attack > card_to_summon.attack && c.card_type == card_type) 
        card_to_summon = c; 
    }

  } else if (card_type == "Buff") {
    for (const Card& c : hands_copy) {

      if (c.card_type == "Buff") {
        // Check if any card of the desired type exists within hands
        if (c.card_name == "null")
          card_to_summon = c; // Reassign null card to the first creature found

        // Since buffs can take health away from the caster, check if it wont kill the bot
        else if (c.hp < 0 && health - c.hp <= 0)
          continue; // Skip the card
        
        else if (health <= BUFF_SELF_TOLERANCE) {
          // Try finding the healthiest buff if health is in the following threshold
          if (c.hp > card_to_summon.hp)
                card_to_summon = c;
  
        } else {
          // Try finding the strongest attack buff
          if (c.attack > card_to_summon.attack) 
            card_to_summon = c;
        }
      }
      
      
    }

  } else if (card_type == "Debuff") { // Debuff
    for (const Card& c : hands_copy) {
      if (c.card_type == "Debuff") {
        // Check if any card of the desired type exists within hands
        if (c.card_name == "null")
          card_to_summon = c; // Reassign null card to the first creature found
  
        // Try finding the debuff that most impact the target's health
        else if (c.hp < card_to_summon.hp)      
          card_to_summon = c;
      }

    }
  }

  return card_to_summon;
}

/// @brief Runs a check for whether a card is summonable or not. If it is, puts the desired card down.
/// @param card_obj The card to be put down.
/// @param arr_name Name of the vector to put the card down from.
/// @param dont_check_mana Flag to avoid checking and using mana to summon `card_obj`.
/// @return Returns 0 for insufficient mana or 1 for enough mana.
int Competitor::put_creature_down(Card card_obj, std::string arr_name, int dont_check_mana) {

  // Find the card index
  int card_index = find_card_index(card_obj, arr_name);

  if (!dont_check_mana) {
    int result = handle_mana(card_obj.mana_cost);
    if (result != mana)
      return 0;
  }

  // Takes the card_obj from the player.hands
  // and moves it to player.battlefield
  hands.erase(hands.begin() + card_index);
  battlefield.push_back(card_obj);

  return 1;

}

/// @brief Uses the `card_obj` instance ID to find the same card in the competitor's `battlefield` and discards it.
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
  // Sort cards by their attack value in descending order
  sort_hand_cards();

  std::vector<Card> iterator = src == "hands" ? hands : battlefield;

  // Yellow color for player's cards, red for bot's cards
  std::string stat_color = color ? "\033[1;33m" : "\033[1;31m";
  
  for (int i = 0; i < iterator.size(); i++) {
    Card c = iterator[i];
    std::string mana_affordability = mana >= c.mana_cost ? "\033[1;32m": "\033[1;31m";
    if (src == "hands") {
      std::string card_info = std::format(
      "{}. \033[1;33mName:\033[0m {} \033[1;33mType:\033[0m {} \033[1;33mCost:\033[0m {}{}\033[0m",
      i + 1, c.card_name, c.card_type, mana_affordability, c.mana_cost
      );

      // Calculate visible length (excluding ANSI escape sequences)
      std::string visible_info = std::regex_replace(
          card_info, std::regex("\033\\[[0-9;]*m"), ""
      );

      int padding = std::max(0, 60 - static_cast<int>(visible_info.length()));

      std::cout << card_info << std::string(padding, ' ')
                << std::format(
                    "\033[1;36m(A: \033[1;31m{}\033[0m \033[1;36m| HP: \033[1;33m{}\033[0m \033[1;36m)\033[0m",
                    c.attack, c.hp
                )
                << std::endl;
    } else {
      std::cout << i + 1 << ". " 
           << std::format("{}Name: \033[0m", stat_color) << c.card_name << " " 
           << std::format("{}Attack: \033[0m", stat_color) << c.attack << " "
           << std::format("{}Health: \033[0m", stat_color) << c.hp << " "
           << std::format("{}Type: \033[0m", stat_color) << c.card_type << std::endl;
    }
  }
}

/// @brief Checks if the mana cost provided is affordable and spends it.
/// @param card_mana_cost Card mana value.
/// @param bot_check Checks if `card_mana_cost` is greater than or equal to 80% of the competitor's current mana.
/// @return Returns the competitor's current mana value if the card is affordable to put down,
/// @return otherwise it returns the difference between the cost and the current mana.
int Competitor::handle_mana(int card_mana_cost, int bot_check) {
  int result = mana - card_mana_cost;

  // Returns a "not affordable" flag if the card's mana cost is greater than or equal to 80% of the competitor's current mana (bot only)
  if (bot_check && card_mana_cost >= mana * 0.8)
    return -1;

  if (result < 0) {
    return result;
  } else {
    mana -= card_mana_cost;
    return mana;
  }

}

void Competitor::bot_summoning_phase(std::vector<Card> hands_copy, Competitor &player, int turn) {

  // Dynamically providing what card type needs to be summoned
  std::string summon_type = (card_sickness == 0 ? "Creature" : 
                            card_sickness == 1 ? "Spell" : 
                            card_sickness == 2 ? "Buff" : "Debuff");

  Card card_to_summon = get_hands_card_by_type(summon_type, hands_copy);

  // If no card type `summon_type` was found
  if (card_to_summon.card_name == "null") {
    if (card_sickness < 3) {
      card_sickness++;
      return bot_summoning_phase(hands_copy, player, turn); // Recursively call the function again
    } else {
      card_sickness = 0;
      return;
    }

  } else {

    // If not enough mana to summon `card_to_summon`, erase it from `hands_copy`
    // If the mana check passes, `handle_mana` already deducts the mana cost from the bot's mana pool
    int enough_mana = handle_mana(card_to_summon.mana_cost, 1);
    if (enough_mana != mana) {
      
      for (int i = 0; i < hands_copy.size(); i++) {
        Card &c = hands_copy[i];
        if (c.instance_id == card_to_summon.instance_id)
          hands_copy.erase(hands_copy.begin() + i);
      }

      // Recursively call the function again to search for another creature with the updated `hands_copy`
      return bot_summoning_phase(hands_copy, player, turn);

    }

  }

  switch (card_sickness) {
    
    case 0: {
      /*
        =========================================================================
        =                            SUMMON CREATURE                            =
        =========================================================================
      */

      // Put creature down, but don't handle mana since this was done above in the beginning of the summoning phase
      put_creature_down(card_to_summon, "hands", 1);

      std::cout 
        << std::format("\n\n\033[1;31m{0} summons \033[1;33m{1}\033[0m for \033[1;36m{2}\033[0m mana... ", name, card_to_summon.card_name, card_to_summon.mana_cost) 
        << std::endl;


      // Bot speaks something
      std::cout 
        << std::format(
          "\033[1;31m{0}\033[0m says: {1}   ", name,
          summon_card_quotes[randint(0, summon_card_quotes.size() - 1)]
        );
      run_load_animation(ANIMATION_INTERVAL + 30);
      std::cout << std::endl << std::endl;
      
      break;
  


    } case 1: {
      /*
        =========================================================================
        =                             SUMMON SPELL                              =
        =========================================================================
      */
     // Start targeting creatures on the battlefield if player has too many
     Card placeholder = Card("null",0,0,0,"null",0);
     Card *target = find_spell_target(player, placeholder);

     std::cout << std::format("\n\033[1;31m{0}\033[0m casts \033[1;33m{1}\033[0m for \033[1;36m{2}\033[0m mana...", name, card_to_summon.card_name, card_to_summon.mana_cost) << std::endl;

     if (target->card_name != "null" && player.battlefield.size() >= TOLERANCE_AGAINST_PLAYER_CREATURES) {
      // Attack a creature

      // Damage feedback
      std::cout << std::format("Damage to \033[1;36m{0}\033[0m: \033[1;33m{1} - {2}\033[0m = \033[1;31m{3}\033[0m   ", 
      player.name, target->hp, card_to_summon.attack, target->hp - card_to_summon.attack);
      run_load_animation(ANIMATION_INTERVAL+ 30);
      std::cout << std::endl;

      // Target takes damage, check if died
      int target_died = target->take_damage(card_to_summon.attack);
      if (target_died) {
        std::cout << std::format("\n\n{} \033[33mdied...\033[0m", target->card_name) << std::endl;
        player.discard_creature(*target);
      }

     } else {
      // Attack player

      // Damage feedback
      std::cout << std::format("Damage to \033[1;36m{0}\033[0m: \033[1;33m{1} - {2}\033[0m = \033[1;31m{3}\033[0m   ", 
      player.name, player.health, card_to_summon.attack, player.health - card_to_summon.attack);
      run_load_animation(ANIMATION_INTERVAL+ 30);
      std::cout << std::endl;

      // Player takes damage, check if died
      int player_died = player.take_damage(card_to_summon.attack);
      if (player_died) 
        std::cout << std::format("\nYou die, \033[1;31m{}\033[0m wins!", name) << std::endl;

     }
      
      break;
    } case 2: {
      /*
        =========================================================================
        =                              SUMMON BUFF                              =
        =========================================================================
      */
      Card placeholder = Card("null",0,0,0,"null",0);
      Card *target = find_buff_target(card_to_summon, placeholder);

      // If a target was found
      if (target->card_name != "null") {
        std::cout << std::format("\n\033[1;31m{0}\033[0m casts \033[1;33m{1}\033[0m for \033[1;36m{2}\033[0m mana...\n", name, card_to_summon.card_name, card_to_summon.mana_cost) << std::endl;

        // Printing the health debuff calculation
        std::cout
        << std::format("\nBuffing \033[1;36m{0}\033[0m's health: \033[1;33m{1} - {2}\033[0m = \033[1;31m{3}\033[0m   ", 
        target->card_name, target->hp, -card_to_summon.hp, target->hp - (-card_to_summon.hp));
        run_load_animation(ANIMATION_INTERVAL);
        std::cout << std::endl;

        if (card_to_summon.attack > 0) {
          std::cout
          << std::format("Buffing \033[1;36m{0}\033[0m's attack: \033[1;33m{1} - {2}\033[0m = \033[1;31m{3}\033[0m   ",
          target->card_name, target->attack, -card_to_summon.attack, target->attack - (-card_to_summon.attack));
          run_load_animation(ANIMATION_INTERVAL);
        }
        
        
        // Buff competitor
        if (target->card_name == name)
          heal(card_to_summon.hp);

        // Buff creature
        else {
          buff_creature(card_to_summon, *target, turn);
        }
        
      }
      
      break;
    } case 3: {
      /*
        =========================================================================
        =                            SUMMON DEBUFF                              =
        =========================================================================
      */

      Card placeholder = Card("null",0,0,0,"null",0);
      Card *target = find_debuff_target(player, placeholder);
      int died = 0;
      
      // Making sure target is not null
      if (target->card_name != "null") {
        std::cout << std::format("\n\033[1;31m{0}\033[0m casts \033[1;33m{1}\033[0m for \033[1;36m{2}\033[0m mana...\n", name, card_to_summon.card_name, card_to_summon.mana_cost) << std::endl;

        // Printing the health debuff calculation
        std::cout
        << std::format("Debuffing \033[1;36m{0}\033[0m's health: \033[1;33m{1} - {2}\033[0m = \033[1;31m{3}\033[0m   ", 
        target->card_name, target->hp, -card_to_summon.hp, target->hp - (-card_to_summon.hp),1);
        run_load_animation(ANIMATION_INTERVAL);
        std::cout << std::endl;

        if (target->card_name != player.name) {
          // Printing the attack debuff calculation
          std::cout
          << std::format("Debuffing \033[1;36m{0}\033[0m's attack: \033[1;33m{1} - {2}\033[0m = \033[1;31m{3}\033[0m   ",
          target->card_name, target->attack, -card_to_summon.attack, target->attack - (-card_to_summon.attack));
          run_load_animation(ANIMATION_INTERVAL);
          std::cout << std::endl;

          // Apply debuffs
          died = debuff_creature(card_to_summon, *target, turn);
        } else {
          // Debuff target is the player
          player.take_damage(card_to_summon.hp);
        }
        
      } 

      // If card died from the debuff
      if (died) {
        std::cout << std::format("\n\n{} \033[33mdied...\033[0m", target->card_name) << std::endl;
        player.discard_creature(*target);
      };

      break;
    } 
    
    default: {
      break;
    }
  }
  
  // `put_creature_down()` already performs the card remove action, so filter creature cards
  if (summon_type != "Creature") {
    int card_index = find_card_index(card_to_summon, "hands"); // Erase summoned card from the bot's hands
    hands.erase(hands.begin() + card_index);
  }

  if (card_sickness < 3) {
    // Updates the card_sickness so other card types can be summoned in the next recursion call
    card_sickness++;
    return bot_summoning_phase(hands_copy, player, turn);
  } else {
    // Reset the card_sickness when all recursions finished
    card_sickness = 0;
    return;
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

/// @brief Sacrificing a creature means to earn mana equal to twice the max hp of `card_obj`. Although the competitor earns mana, the cost of the sacrifice is to suffer from about twenty percent of the `card_obj`'s attack on the competitor's own health. This function will also handle erasing `card_obj` from `battlefield`.
/// @param card_obj Card object instance.
/// @param fight_back_value About twenty percent of the `card_obj` attack value.
void Competitor::sacrifice(Card card_obj, int fight_back_value) {
  health -= fight_back_value; // Pays the sacrifice price
  mana += card_obj.max_hp * 2; // Gains mana for the value of the creature max health points times 2

  // Removes the sacrificed creature from the player's battlefield
  int card_index = find_card_index(card_obj, "battlefield");
  battlefield.erase(battlefield.begin() + card_index);
}
/// @brief Will use a recursive method to defend against attackers by filtering the `defenders_arr` to provide the most suitable card to defend against a card.
/// @param defenders_arr An array containing all bot's battlefield cards at first, but gets filtered if required to. Its new filtered version will be fed into the function recursivelly.
/// @param player Player object instance.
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

      std::cout << std::format("\n\033[1;32m{0}\033[0m attacks: \033[1;32m{1} - \033[1;33m{2}\033[0m = \033[31m{3}\033[0m    ",
      attacker->card_name, defender->hp, attacker->attack, defender->hp - attacker->attack);
      run_load_animation(ANIMATION_INTERVAL + 30);
      std::cout << std::endl;

      std::cout << std::format("\033[1;31m{0}\033[0m defends: \033[1;31m{1} - \033[1;33m{2}\033[0m = \033[31m{3}\033[0m    ",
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

    std::cout << std::format("\033[1;32m{0}\033[0m attacks: \033[1;32m{1} - \033[33m{2}\033[0m = \033[31m{3}\033[0m   ",
    attacker->card_name, health, attacker->attack, health - attacker->attack);
    run_load_animation(ANIMATION_INTERVAL + 30);
    int bot_died = take_damage(attacker->attack);
    if (bot_died) {
      std::cout << format("\n\n\033[1;31m{}\033[0m died...", name);
      return;
    }
  }
      
  // Untap the most recent attacker so the other attackers are handled next recursive call
  attacker->tapped = 0;

  return bot_defense_phase(defenders_arr, player); // Recursion call

  
}

/// @brief Finds the lowest hp `battlefield` card and mark is a target.
/// @param player Player object instance.
/// @return Returns the lowest hp card in the `player` battlefield.
Card* Competitor::find_spell_target(Competitor &player, Card &placeholder) {
  Card *target = &placeholder;

  for (Card &c : player.battlefield)  {
    if (target->card_name == "null") {
      target = &c;

    } else if (c.hp < target->hp)
      target = &c;
      
    }
    
    return target;
  } 

/// @brief Will target the player if player's `battlefield` is empty or player's `health` is smaller than or equal to 50. Otherwise, the algorithm will search for the least healthy creature to target.
/// @param player Player object instance.
/// @return Returns the target card.
Card* Competitor::find_debuff_target(Competitor &player, Card &placeholder) {  
  Card *target = &placeholder;

  // If no card was found or player is low hp, target the player competitor
  if (player.battlefield.empty() || player.health <= 50) {
    target->card_name = player.name;
    target->hp = player.health;
    return target;

  } else {

    // Search for the least healthy creature to debuff
    for (Card &c : player.battlefield) {      
      if (target->card_name == "null") {
        target = &c;

      } else {
        if (c.hp < target->hp) 
          target = &c;
        
      }
    }


  }

  return target;
}

/// @brief Finds the best target to buff. Will prevent buffing the competitor's health if `card_obj` has negative `hp` values and will try to always heal the competitor if under 50 hit points. Will always check if there are creatures in the battlefield to figure out if it will prioritize targeting the strongest or least healthy card in the battlefield.
/// @param card_obj Buff card.
/// @return Returns the target to be buffed.
Card* Competitor::find_buff_target(Card &card_obj, Card &placeholder) {
  Card *target = &placeholder;

  // Don't cast buff if battlefield is empty and if it reduces the target hp
  // if (card_obj.hp <= 0 && battlefield.empty()) {
  //   return target;
  // }

  // If there is no creature in the battlefield and the buff card heals the bot, then heal self
  if (battlefield.empty() && card_obj.hp > 0) {
    target->card_name = name;
    target->hp = health;

  } else {
    for (Card &c : battlefield) {

        if (c.card_name == "null")
          target = &c; // Assign the first card in the iteration if `target` is null
  
        else {
          // If it buffs more attack than health points
          if (card_obj.attack > card_obj.hp)
            if (c.attack > target->attack)
              target = &c; // Find the strongest card
  
          // If it buffs more health than attack points 
          else
            if (target->hp > c.hp)
              target = &c; // Find the least healthy card
        }
      
    }
      
  }

  return target;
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
    total_mana_gained += c.max_hp * 2;
    sacrifice(c, c.attack * SACRIFICE_FACTOR);
  }

  return total_mana_gained;
}

/// @brief Applies `modifier` to `card_obj` by indexing the `battlefield` directly.
/// @param card_obj Card object instance.
/// @param modifier Buff or debuff modifier.
void Competitor::apply_modifier(Card &card_obj, Modifier &modifier) {
  int card_index = find_card_index(card_obj, "battlefield");
  battlefield[card_index].modifiers.push_back(modifier);
}

/// @brief  Will check if `card_obj` has hp > 0 and attack > 0 and apply these buffs to `target`. Will also apply a modifier record to `target`.
/// @param card_obj Buff card.
/// @param target Card to be buffed.
void Competitor::buff_creature(Card &card_obj, Card &target, int turn) {
  Modifier buff_modifier;
  if (card_obj.hp) {
    target.heal(card_obj.hp); // Buff health
    buff_modifier.hp_val = card_obj.hp;
  } else buff_modifier.hp_val = 0;
  if (card_obj.attack) {
    target.attack += card_obj.attack; // Buff attack
    buff_modifier.attack_val = card_obj.attack;
  } else buff_modifier.attack_val = 0;

  // Adding the modifier to the buffed card
  buff_modifier.modifier_name = card_obj.card_name;
  buff_modifier.modifier_type = "Buff";
  buff_modifier.turn = turn;
  buff_modifier.id = card_obj.instance_id;

  // Applies the buff modifier
  apply_modifier(card_obj, buff_modifier);
}

/// @brief Applies the debuff from `card_obj`'s attack and hp to `target`. Will also apply a` modifier record to `target`.
/// @param card_obj Debuff card.
/// @param target Card to be debuffed.
/// @return Returns 0 if the target survived the debuff, 1 otherwise.
int Competitor::debuff_creature(Card &card_obj, Card &target, int turn) {
  Modifier debuff_modifier;
  int died = 0;
  if (card_obj.hp) {
    died = target.take_damage(card_obj.hp); // Debuff health
    debuff_modifier.hp_val = card_obj.hp;
  } 
  if (card_obj.attack) {
     target.attack -= (-card_obj.attack); // Debuff attack
     debuff_modifier.attack_val = card_obj.attack;
  }

  // Adding the modifier to the buffed card
  debuff_modifier.modifier_name = card_obj.card_name;
  debuff_modifier.modifier_type = "Debuff";
  debuff_modifier.turn = turn;
  debuff_modifier.id = card_obj.instance_id;
  
  
  // Applies the debuff modifier
  card_obj.modifiers.push_back(debuff_modifier);
  apply_modifier(card_obj, debuff_modifier);
  return died;
}

/// @brief Taps all creatures in the bot's `battlefield`.
void Competitor::bot_creature_attack_phase() {
  if (!battlefield.empty()) {
    tap_all_cards();

    // Print statements to provide feedback on bot's attacks
    std::cout << std::format("\n\n\033[1;31m{} \033[1;31mtaps\033[0m all his cards   ", name);
    run_load_animation(ANIMATION_INTERVAL + 30);
    std::cout << std::endl;
    std::cout << std::format("\033[1;31m{0}\033[0m says: {1}   ", name, attack_quotes[randint(0, attack_quotes.size() - 1)]);
    run_load_animation(ANIMATION_INTERVAL + 30);
    std::cout << std::endl;
  }
}

/// @brief Will choose a creature from the bot's battlefield to sacrifice and earn mana from.
void Competitor::bot_sacrificing_phase() {
  Card placeholder = Card("null", 0, 0, 0, "null", 0);
  Card *offering = &placeholder;

  // Checks if any card in hands is affordable
  int affordable = 0;
  for (Card &c : hands) {
    affordable = mana - c.mana_cost;
    if (affordable >= 0) { // There is an affordable card in hands
      break;
    }
  }

  // Only sacrifice creatures if minimum mana criteria is met or if bot has too many cards in hands and no affordable card to summon
  if (mana <= MIN_MANA_TO_SACRIFICE || (affordable < 0 && hands.size() >= 5)) {

    // Check for creatures on the battlefield
    if (!battlefield.empty()) {
      for (Card &c : battlefield) {
        if (offering->card_name == "null")
          offering = &c;
        else if (c.max_hp > offering->max_hp)
          offering = &c;
      }

      // If a offering for the sacrifice was found
      if (offering->card_name != "null") {
        int fight_back_value = offering->attack * SACRIFICE_FACTOR;

        std::cout << std::format("\033[1;31m{0}\033[0m sacrifices \033[1;33m{1}\033[0m to earn \033[1;36m{2}\033[0m mana...    ",
        name, offering->card_name, offering->max_hp * 2);
        run_load_animation(ANIMATION_INTERVAL);
        std::cout << std::endl;
        
        std::cout << std::format("\033[1;33m{0}\033[0m fights back dealing \033[1;31m{1}\033[0m of damage to \033[1;31m{2}\033[0m's health...  ",
        offering->card_name, fight_back_value, name);
        run_load_animation(ANIMATION_INTERVAL);
        std::cout << std::endl << std::endl;
    
        sacrifice(*offering, fight_back_value);
      }

    }
  }
 
}