#include <iostream>
#include <string>
#include <regex>
#include <format>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include "utils.h"
#include "classes/Announcer.h"
#include "classes/Competitor.h"
#include "classes/Manager.h"
#include "additional.h"

using namespace std;

/// @brief Will indicate how much mana will be lost by summoning the creature, handles the card location switch between the `cmp`'s hands to its battlefield and uses `anc` to announce the changes done by the function.
/// @param card_instance Card object instance.
/// @param cmp Competitor.
/// @param anc Announcer.
/// @return Returns `1` if the competitor is under card sickness and can't summon the creature.
int put_creature_down(Card &card_instance, Competitor &cmp, Announcer &anc) {
  // Can't put creature down due to summon sickness    
  if (!cmp.summon_sickness[0])
    return 1; 

  int final_choice = anc.issue_card_down(card_instance, cmp);
  if (final_choice) {
    int success = cmp.put_creature_down(card_instance, "hands");
    
    if (success) {
      cmp.summon_sickness[0] = 0;
      anc.say(format("\n\033[44mSummoning\033[0m {}...   ", card_instance.card_name), 1);
      run_load_animation(ANIMATION_INTERVAL);
    } else {
      anc.say(format("\n\033[41mUnable to summon {} due to insufficient mana... \033[0m", card_instance.card_name), 1);
      run_load_animation(ANIMATION_INTERVAL);
    }
  }

  return 0;
}

/// @brief Makes sure to validate the player's target choice, avoiding going out of bounds. Announces what changes are about to happen. Finally will apply all changes to the target competitor according to what the attacker chose. =D
/// @param card_instance Card object instance.
/// @param cmp Player.
/// @param cmp_2 Bot.
/// @param anc Announcer.
/// @return `1` for spell sickness, `2` for buff sickness and `3` for debuff sickness.
int put_castable_down(Card &card_instance, Competitor &cmp, Competitor &cmp_2, Announcer &anc, int turn) {
  // Return different numbers in regards to the card type sickness
  if (cmp.summon_sickness[1] == 0 && card_instance.card_type == "Spell")
    return 1;
  else if (cmp.summon_sickness[2] == 0 && card_instance.card_type == "Buff")
    return 2;
  else if (cmp.summon_sickness[3] == 0 &&  card_instance.card_type == "Debuff")
    return 3;

  int final_choice = anc.issue_card_down(card_instance, cmp, 1);

  if (final_choice) {

    cout << endl; // New line separator before any casting option

    // Check for enough mana
    int result = cmp.mana - card_instance.mana_cost;
    if (result <= 0) {
      anc.say(format("\n\033[1;31mNot enough mana to deploy {}.\033[0m    ", card_instance.card_name),1);
      cout << endl;
      return 0;
    }

    // ================================================ CAST BUFF ================================================
    if (card_instance.card_type == "Buff") {
      anc.say(format("1. \033[1;33mCast on\033[0m {} \033[1;44m(You)\033[0m", cmp.name));
      if (cmp.battlefield.size() > 0) 
        for (int i = 0; i < cmp.battlefield.size(); i++) {
          Card &c = cmp.battlefield[i];
          anc.say(format("{0}. \033[1;33mCast on\033[0m {1}", i+2, c.card_name));
        }

      // Player buff actions
      anc.say("\n\033[46mYour actions:\033[0m");
      std::string c_index_n = anc.question("Select a card by its index number:");
      
      // Go back to main panel for when user types 0
      if (stoi(c_index_n) <= 0) {
        anc.back();
        return 0;
      } else if (stoi(c_index_n) == 1) { // Cast on self
        anc.say(format("Buffing health points: \033[1;31m{0} + {1}\033[0m = \033[1;32m{2}\033[0m   ", 
        cmp.health, card_instance.hp, cmp.health + card_instance.hp), 1);       
        cmp.heal(card_instance.hp); // Buff health
        cmp.summon_sickness[2] = 0; // Updating summon sickness 
        cmp.handle_mana(card_instance.mana_cost); // Spend mana
        run_load_animation(ANIMATION_INTERVAL, 15);
        return 0; // Stop the function execution
      }

      // Check if the indexed card is in the battlefield's bounds
      int bf_index = stoi(c_index_n) - 2;
      while (bf_index >= cmp.battlefield.size()) {
        c_index_n = anc.question("Index out of bounds, try again:");
        bf_index = stoi(c_index_n) - 2;
      }

      // Buff print feedback
      Card &c = cmp.battlefield[bf_index];
      anc.say(format("\nBuffing health points: \033[1;31m{0} + {1}\033[0m = \033[1;32m{2}\033[0m   ", 
        c.hp, card_instance.hp, c.hp + card_instance.hp));
      anc.say(format("Buffing attack points: \033[1;31m{0} + {1}\033[0m = \033[1;32m{2}\033[0m   ",
        c.attack, card_instance.attack, c.attack + card_instance.attack), 1);

      cmp.buff_creature(card_instance, c, turn); // Buff target card
      cmp.summon_sickness[2] = 0; // Updating summon sickness 
      cmp.handle_mana(card_instance.mana_cost); // Spend mana
      run_load_animation(ANIMATION_INTERVAL, 15);

    // ================================================ CAST DEBUFF ================================================
    } else if (card_instance.card_type == "Debuff") {
      anc.say(format("1. \033[1;33mCast on \033[1;31m{}\033[0m", cmp_2.name));

      if (cmp_2.battlefield.size() > 0) 
        for (int i = 0; i < cmp_2.battlefield.size(); i++) {
          Card &c = cmp_2.battlefield[i];
          anc.say(format("{0}. \033[1;33mCast on\033[0m {1}", i+2, c.card_name));
        }

      // Player debuff actions
      anc.say("\n\033[46mYour actions:\033[0m");
      std::string c_index_n = anc.question("Select a card by its index number:");

      // Go back to main panel for when user types 0
      if (stoi(c_index_n) == 0) {
        anc.back();
        return 0;
      } else if (stoi(c_index_n) == 1) { // Cast on enemy soulstealer
        anc.say(format("Debuffing health points: \033[1;33m{0} - {1}\033[0m = \033[1;31m{2}\033[0m   ", 
        cmp_2.health, -card_instance.hp, cmp_2.health - (-card_instance.hp)), 1);       
        
        if (card_instance.hp) cmp_2.take_damage(card_instance.hp); // Attack health
        cmp.summon_sickness[3] = 0; // Updating summon sickness 
        cmp.handle_mana(card_instance.mana_cost); // Spend mana
        run_load_animation(ANIMATION_INTERVAL, 15);
        return 0; // Stop the function execution
      }

      // Check if the indexed card is in the battlefield's bounds
      int bf_index = stoi(c_index_n) - 2;
      while (bf_index >= cmp_2.battlefield.size()) {
        c_index_n = anc.question("Index out of bounds, try again:");
        bf_index = stoi(c_index_n) - 2;
      }

      Card &c = cmp_2.battlefield[bf_index]; // Variable reference to the debuff target
      int died = 0; // Used to check if creature died after been debuffed

      // Printing the debuff calculation
      anc.say(format("\nDebuffing health points: \033[1;33m{0} - {1}\033[0m = \033[1;31m{2}\033[0m   ", 
        c.hp, -card_instance.hp, c.hp - (-card_instance.hp)));
      run_load_animation(ANIMATION_INTERVAL);
      anc.say(format("Debuffing attack points: \033[1;33m{0} - {1}\033[0m = \033[1;31m{2}\033[0m   ",
        c.attack, -card_instance.attack, c.attack - (-card_instance.attack)), 1);
      run_load_animation(ANIMATION_INTERVAL);

      died = cmp.debuff_creature(card_instance, c, turn); // Applying the debuff to `c`
      cmp.summon_sickness[3] = 0; // Updating summon sickness  
      cmp.handle_mana(card_instance.mana_cost); // Spend mana
      
      // If card died from the debuff
      if (died) {
        anc.say(format("\n\n{} \033[33mdied...\033[0m", c.card_name));
        cmp_2.discard_creature(c);
      };
      
    // ================================================ CAST SPELL ================================================
    } else if (card_instance.card_type == "Spell") {
      anc.say(format("1. \033[1;33mCast on \033[1;31m{}\033[0m", cmp_2.name));

      if (cmp_2.battlefield.size() > 0) 
        for (int i = 0; i < cmp_2.battlefield.size(); i++) {
          Card &c = cmp_2.battlefield[i];
          anc.say(format("{0}. \033[1;31mCast on\033[0m {1}", i+2, c.card_name));
        }

      // Player spell actions
      anc.say("\n\033[46mYour actions:\033[0m");
      std::string c_index_n = anc.question("Select a card by its index number:");

      // Go back to main panel for when user types 0
      if (stoi(c_index_n) == 0) {
        anc.back();
        return 0;
      } else if (stoi(c_index_n) == 1) { // Cast on enemy soulstealer
        anc.say(format("Damage calculation: \033[1;33m{0} - {1}\033[0m = \033[1;31m{2}\033[0m   ", 
        cmp_2.health, card_instance.attack, cmp_2.health - card_instance.attack), 1);       
        int cmp_died = cmp_2.take_damage(card_instance.attack);
        cmp.summon_sickness[1] = 0; // Updating summon sickness 
        cmp.handle_mana(card_instance.mana_cost); // Spend mana
        run_load_animation(ANIMATION_INTERVAL, 15);
        if (cmp_died) anc.say(format("\n\n{} \033[33mdied...\033[0m", cmp_2.name));

      } else {
        // Check if the indexed card is in the battlefield's bounds
        int bf_index = stoi(c_index_n) - 2;
        while (bf_index >= cmp_2.battlefield.size()) {
          c_index_n = anc.question("Index out of bounds, try again:");
          bf_index = stoi(c_index_n) - 2;
        }
  
        int died = 0;
        Card &c = cmp_2.battlefield[bf_index]; 
        anc.say(format("Damage calculation: \033[1;33m{0} - {1}\033[0m = \033[1;31m{2}\033[0m   ", 
        c.hp, card_instance.attack, c.hp - card_instance.attack), 1);
        if (card_instance.attack) died = c.take_damage(card_instance.attack); // Attack health
        cmp.card_sickness++; // Updating sickness
        cmp.handle_mana(card_instance.mana_cost); // Spend mana
        run_load_animation(ANIMATION_INTERVAL, 15);
        
        // If card died from the spell
        if (died) {
          anc.say(format("\n\n{} \033[33mdied...\033[0m", c.card_name));
          cmp_2.discard_creature(c);
        }

      };

    }

    // Erase card from hands
    int card_index = cmp.find_card_index(card_instance, "hands");
    cmp.hands.erase(cmp.hands.begin() + card_index);
    
  }

  return 0;
}

/// @brief Will take care of advancing the turn, drawing cards for competitors and reseting card sickness.
/// @param cmp Competitor.
/// @param mgr Game manager.
void begin_new_turn(Competitor &cmp, Manager &mgr, Announcer anc) {
  mgr.turn++;
  // Reseting bot's summons sickness
  cmp.card_sickness = 0;
  // Reseting player's summon sickness
  for (int &sickness : cmp.summon_sickness)
    sickness = 1;

  // Untap tapped cards
  cmp.untap_battlefield_cards();

  // Check if the deck is not empty
  if (cmp.deck.cards.size() <= 0) {
    anc.say(format("\n\033[1;33m{}'s\033[0m deck ran out of cards, \033[1;31mcan't draw anymore\033[0m", cmp.name));
    cout << endl;

  } else {
    Card drawn_card = cmp.deck.draw_card(1)[0];
    cmp.hands.push_back(drawn_card);

  }
}

int main()
{
  // Seeding the random number generator once, so random 
  // numbers come differently than the last program execution
  srand(time(0));

  // Instantiating classes
  Announcer announcer;
  Competitor player("");
  Competitor bot(random_bot_names[randint(0, random_bot_names.size() - 1)]);
  Manager manager;

  // Program boot up question
  int should_exit = announcer.greet();
  if (should_exit) return 0;
  
  // Get the user name
  string name;
  name = announcer.question("What is your name, adventurer?", true, false);
  
  // Validate user name
  while (!regex_match(name, regex("^[a-zA-Z]+$")) || name.length() > 15) {
    name = announcer.question("Format your name as a single word, no spaces, special symbols or numbers, please. Also, keep it in the range of 15 characters.", true, false);
  }

  cout << endl; // New line separator
  
  // Validate user name input
  if (name == "exit" || name == "quit" || name == "back" || name == "q") {
    announcer.say("Farewell, then...\n");
    return 0;
  } else {
    name = neatify_word(name); // Turns uTHeR to Uther
    player.name = name;
  }
  
  string draw_cards = announcer.question("Are you ready to draw your cards? (yes or no)");

  if (draw_cards == "yes" || draw_cards == "y" || draw_cards == "1") {
    announcer.say("\n\033[44mDrawing cards... \033[0m  ", 1);
    run_load_animation(ANIMATION_INTERVAL);
    player.feed_deck(); // Creates the deck for the player
    bot.feed_deck(); // Creates the bot deck
    
    cin.ignore(); // Makes the code don't crash at this point in the program execution

    // Drawing cards    
    player.hands = player.deck.draw_card(N_START_CARDS);
    bot.hands = bot.deck.draw_card(N_START_CARDS);
    cout << endl; // New line separator
  } else {
    announcer.say("Farewell, then...\n");
    return 0;
  }
  
  std::string command;

  announcer.say("\n\033[1;31mThe game begins!\033[0m");

  announcer.say(format("\nYou play against \033[1;31m{}\033[0m.", bot.name));

  // Main game loop
  while(true) {

    // Will check if any of the competitor lost and end the game accordingly
    int game_over = manager.CheckWinner(player, bot);
    if (game_over) break;

    /*
      ==============================================================================================
      =                                     DEFENSE PHASE                                          =
      ==============================================================================================
    */

    // If bot is attacking show the defense phase title art
    if (!bot.get_tapped_cards().empty()) {
      cout << endl;
      announcer.say("\033[1;33m===========================================");
      announcer.say("=              \033[1;32mDEFENSE PHASE\033[1;33m              =");
      announcer.say("===========================================\033[0m\n");
    }

    while (!bot.get_tapped_cards().empty()) {

      // Toggle player defense phase on
      if (!player.defense_phase) player.defense_phase = 1;

      vector<Card*> tapped_cards = bot.get_tapped_cards();

      // Choosing who to defend with
      announcer.say(format("\033[1;31m{}\033[0m is attacking you, choose your defenses:\n", bot.name));

      // Display the attackers
      announcer.say(format("\n\033[1;41mAttackers:\033[0m\n"));
      for (Card *c : tapped_cards) {
        announcer.say(format("\033[1;31mName:\033[0m {0} -- (\033[31mA:\033[0m {1} | \033[32mHP:\033[0m {2})", 
          c->card_name, c->attack, c->hp));
      }      

      // Display all defender options
      announcer.say(format("\n\033[1;42mDefense choice:\033[0m\n"));
      announcer.say(format("1. \033[1;33mDefend with\033[0m {0} \033[1;44m(You)\033[0m -- (\033[32mHP:\033[0m {1})", player.name, player.health));
      for (int i = 0; i < player.battlefield.size(); i++) {
        Card &c = player.battlefield[i];
        if (!c.tapped)
          announcer.say(format("{0}. \033[1;33mDefend with\033[0m {1} -- (\033[31mA:\033[0m {2} | \033[32mHP:\033[0m {3})",
            i+2, c.card_name, c.attack, c.hp));
      }

      // Get the defender
      std::string defender_index = announcer.question("\nSelect the defender by its index number: ");
      while (stoi(defender_index) < 1 || 
      (!player.battlefield.empty() && stoi(defender_index) > player.battlefield.size() + 1) || 
      (player.battlefield.empty() && stoi(defender_index) > 1)) {
        defender_index = announcer.question("\nIndex out of bounds, try again: ");
      }

      Card placeholder = Card("null", 0,0,0,"null",0);
      Card *defender = &placeholder;

      if (defender_index == "1") {
        // Taking the damage on HP
        defender->card_name = player.name;
      } else {
        // Reassigning the defender index to match the battlefield indexing numbers
        defender_index = to_string(stoi(defender_index) - 2);
        while (stoi(defender_index) < 0 && stoi(defender_index) >= player.battlefield.size()) {
          defender_index = announcer.question("\nIndex out of bounds, try again: ");
          defender_index = to_string(stoi(defender_index) - 2);
        }
  
        defender = &player.battlefield[stoi(defender_index)];
      }


      cout << endl;
      for (int i = 0; i < tapped_cards.size(); i++) {
        Card *c = tapped_cards[i];
        announcer.say(format("{0}. Defend against \033[1;31m{1}\033[0m",i+1, c->card_name));
      }

      // Get the attacker
      std::string attacker_index = announcer.question("\nWhich \033[1;31mcreature\033[0m you are defending against? ");

      while (stoi(attacker_index) <= 0 || stoi(attacker_index) > tapped_cards.size()) {
        attacker_index = announcer.question("\nIndex out of bounds, try again: ");
      }
      Card *attacker = tapped_cards[stoi(attacker_index) - 1];

      // Taking damage on health
      if (defender->card_name == player.name) {
        // Clash details
        announcer.say(format("\033[1;31m{0}\033[0m attacks: \033[1;33m{1} - {2}\033[0m = \033[31m{3}\033[0m   ", 
        attacker->card_name, player.health, attacker->attack, player.health - attacker->attack),1);
        run_load_animation(ANIMATION_INTERVAL);

        // If the player died from the clash
        int died = player.take_damage(attacker->attack);
        if (died) {
          announcer.say("\n\033[1;31mYou died\033[0m\n");
          break;
        }

        // Update the defense phase by untapping the creature that just got tackled  
        attacker->tapped = 0;
        cout << endl;
        
      } else {
        
        // Battle details
        announcer.say(format("\n\033[1;32mDefender:\033[0m {} \033[1;44m(You)\033[0m", defender->card_name));
        announcer.say(format("\033[1;31mAttacker:\033[0m {0} \033[1;41m({1})\033[0m", attacker->card_name, bot.name));
        announcer.say("\n\033[1;33mThe clash begins...\033[0m   ", 1);
        run_load_animation(ANIMATION_INTERVAL + 30);
        
        // Damage calculations
        announcer.say(format("\n\033[1;31m{0}\033[0m attacks: \033[1;32m{1} - \033[1;33m{2}\033[0m = \033[31m{3}\033[0m   ", 
        attacker->card_name, defender->hp, attacker->attack, defender->hp - attacker->attack),1);
        run_load_animation(ANIMATION_INTERVAL + 30);
        cout << endl;
        announcer.say(format("\033[1;32m{0}\033[0m defends: \033[1;31m{1} - \033[1;33m{2}\033[0m = \033[31m{3}\033[0m   ", 
        defender->card_name, attacker->hp, defender->attack, attacker->hp - defender->attack),1);
        run_load_animation(ANIMATION_INTERVAL + 30);
        cout << endl;

        // Take damage and figure out if any card dies
        int d_died = defender->take_damage(attacker->attack);
        int a_died = attacker->take_damage(defender->attack);

        // If the defender dies
        if (d_died) {
          announcer.say(format("\n\033[1;32m{} \033[1;31mdies...\033[0m \033[1;44m(You)\033[0m", defender->card_name));
          player.discard_creature(*defender);
          
        } else {
          // Defender is now tapped, it can't defend again in this defense phase
          defender->tapped = 1;
        }
        
        // If the attacker dies
        if (a_died) {
          announcer.say(format("\n\033[1;31m{0} dies...\033[0m \033[1;41m({1})\033[0m", attacker->card_name, bot.name));
          bot.discard_creature(*attacker);

        } else {
          // Update the defense phase by untapping the creature that just got tackled  
          attacker->tapped = 0;
        }

        cout << endl;
      }      
    }

    // Untap all defender cards from previous defense phase
    if (player.defense_phase) {
      player.untap_battlefield_cards();
      player.defense_phase = 0;
    }
    
    // Will check if any of the competitor lost and end the game accordingly
    game_over = manager.CheckWinner(player, bot);
    if (game_over) break;

    // Player and bot status bars
    manager.DrawStatusBar(player, bot);

    // Bot provoke lines
    announcer.say(
      format("\033[1;31m{0}\033[0m says: {1}\n", bot.name, provoke_quotes[randint(0, provoke_quotes.size() - 1)])
    );

    // Announcer saying that it is the player's turn
    announcer.say(format("\033[1;34m{}\033[0m's turn, ready yourself.\n", player.name));

    // Main panel commands
    command = announcer.question("1. Check your hands...\n2. Check the battlefield...\n3. End turn...\n4. Check tapped creatures...\n5. Help...\n6. Surrender...\n");


    /*
      ==============================================================================================
      =                                    CHECK YOUR HANDS                                        =
      ==============================================================================================
    */

    if (command == "1") {
      cout << endl;

      // ======================= SHOW HANDS =======================
      player.show_cards_list("hands");

      // Player actions regarding hands cards
      cout << endl;
      announcer.say("\033[46mYour actions:\033[0m");
      std::string action = announcer.question("1. Inspect a card...\n2. Put a card down...\n3. Go back...");

      // Transforming action into a dynamic value
      if (action == "1") action = "inspect";
      else if (action == "2") action = "down";

      if (action == "inspect" || action == "down") {
        std::string card_choice_index = announcer.question("\nSelect a card by its index number: ");

        // Handling the special case when the user chooses 0
        // For some reason the program would crash if not handled like so
        if (card_choice_index == "0") continue;
        
        // Validate if the card index selected exists in the competitor's hands
        int is_validated = announcer.validate_number_choice(card_choice_index);
        while(!is_validated || std::stoi(card_choice_index) > player.hands.size()) {
          card_choice_index = announcer.question("\033[1;31mAttention!\033[0m - Couldn't find the desired card, try again.\n");
          is_validated = announcer.validate_number_choice(card_choice_index);
        }

        // Get the card by the index (subtract 1) from the competitor's hands
        Card card_instance = player.hands[std::stoi(card_choice_index) - 1];

        // Handling which function to call depending if the 
        // user wants to inspect or put down the card
        if (action == "inspect") {
          std::string action_inspect = announcer.issue_inspect_card(card_instance, manager, "1. Put card down...\n2. Go back...");

          if (action_inspect == "1") {
            
            // Check what type of card will be summoned: castable or creature
            if (card_instance.card_type == "Creature") {

              // If the player's battlefield is full, don't summon more creatures
              if (player.battlefield.size() == CREATURES_TOTAL) {
                announcer.say("You can't summon more creatures, the \033[1;31mbattlefield reached its limit.\033[0m    ",1);
                run_load_animation(ANIMATION_INTERVAL);
                continue;
              }
              
              int sick = put_creature_down(card_instance, player, announcer);
              if (sick) announcer.say("\033[1;31mCreature sickness\033[0m | Can't summon more creatures this turn.   ", 1);
              run_load_animation(ANIMATION_INTERVAL + 30);

            } else {
              int sick = put_castable_down(card_instance, player, bot, announcer, manager.turn);
              if (sick) announcer.say(
                format("\033[1;31m{0} sickness\033[0m | Can't summon more {1}s this turn.   ",
                card_instance.card_type, lower(card_instance.card_type))
              ), 1;
              run_load_animation(ANIMATION_INTERVAL + 30);

              // Checks if player killed bot with any castable
              game_over = manager.CheckWinner(player, bot);
              if (game_over) break;

            }

          } else {
            cout << endl;
          }
          
        } else {

          // Check what type of card will be summoned: castable or creature
          if (card_instance.card_type == "Creature") {

            // If the player's battlefield is full, don't summon creature
            if (player.battlefield.size() == CREATURES_TOTAL) {
              announcer.say("\nYou can't summon more creatures, the \033[1;31mbattlefield reached its limit.\033[0m",1);
              run_load_animation(ANIMATION_INTERVAL);
              cout << endl;
              continue;
            }

            int sick = put_creature_down(card_instance, player, announcer);
            if (sick) announcer.say("\033[1;31mCreature sickness\033[0m | Can't summon more creatures this turn.   ", 1);
            run_load_animation(ANIMATION_INTERVAL);

          } else {
            int sick = put_castable_down(card_instance, player, bot, announcer, manager.turn);
            if (sick) announcer.say(
              format("\033[1;31m{0} sickness\033[0m | Can't summon more {1}s this turn.   ",
              card_instance.card_type, lower(card_instance.card_type)), 1
            );
            run_load_animation(ANIMATION_INTERVAL);

            // Checks if player killed bot with any castable
            game_over = manager.CheckWinner(player, bot);
            if (game_over) break;

          }
          
        };

      } else {
        cout << endl;
      }

    /*
      ==============================================================================================
      =                                  CHECK YOUR BATTLEFIELD                                    =
      ==============================================================================================
    */

    } else if (command == "2") {
      cout << "\n\033[1;33m=======================================================\n" 
           << "=                     BATTLEFIELD                     =\n"
           << "=======================================================\033[0m"
           << endl;
      manager.DrawBattlefield(player.battlefield, bot.battlefield);

      // Actions
      string bf_action = announcer.question("\n1. Inspect own battlefield cards...\n2. Check enemy's cards...\n3. Tap all cards...\n4. Untap all cards...\n5. Sacrifice all cards...\n6. Go back...");

      if (bf_action == "1") { // ====================== INSPECT OWN BATTLEFIELD ======================
        if (player.battlefield.size() <= 0) {
          announcer.say("\n\033[44mNo cards found on your battlefield... \033[0m", 1);
          run_load_animation(ANIMATION_INTERVAL);
          continue;
        }

        // Title for battlefield cards
        cout << endl;
        announcer.say("\033[44mBattlefield cards:\033[0m");
        cout << endl;
        
        // Lists all the battlefield cards
        player.show_cards_list("bf");
        
        // Player actions regarding battlefield cards
        announcer.say("\n\033[46mYour actions:\033[0m");
        std::string bf_action_2 = announcer.question("1. Inspect a card to attack or sacrifice...\n2. Go back...");
        
        if (bf_action_2 == "1") { // ====================== INSPECT A CARD ======================
          std::string card_choice_index = announcer.question("\nSelect a card by its index number: ");

          // Handling the special case when the user chooses 0
          // For some reason the program would crash if not handled like so
          if (card_choice_index == "0") continue;
          
          // Validate if the card index selected exists in the competitor's hands
          int is_validated = announcer.validate_number_choice(card_choice_index);
          while(!is_validated || std::stoi(card_choice_index) > player.hands.size()) {
            card_choice_index = announcer.question("\033[1;31mAttention!\033[0m - Couldn't find the desired card, try again.\n");
            is_validated = announcer.validate_number_choice(card_choice_index);
          }
          
          // Get the card by the index (subtract 1) from the competitor's battlefield
          Card &card_instance = player.battlefield[std::stoi(card_choice_index) - 1];
          
          // Handling which function to call depending if the 
          // user wants to inspect or put down the card
          manager.InspectCard(card_instance);
          announcer.say("\n\033[46mYour actions:\033[0m");

          // Handling dynamic guard and attack situations
          string action_msg = card_instance.tapped 
          ? "1. Guard (Untap)...\n2. Sacrifice...\n3. Go back..."
          : "1. Attack (Tap)...\n2. Sacrifice...\n3. Go back...";

          string action_inspect = announcer.question(action_msg);

          if (action_inspect == "1") { // ====================== ATTACK/GUARD ======================

            if (card_instance.tapped) {
              // Untaps a card (Guard Move)
              announcer.say(format("\033[35mGuard move\033[0m | Untapping \033[1;33m{}\033[0m...", card_instance.card_name));
              run_load_animation(ANIMATION_INTERVAL);
              card_instance.tapped = 0;

            } else {
              // Taps a card (Attack move)
              announcer.say(format("\033[31mAttack move\033[0m | Tapping \033[1;33m{}\033[0m...   ", card_instance.card_name),1);
              run_load_animation(ANIMATION_INTERVAL);
              card_instance.tapped = 1;
            }

            announcer.back();

          } else if (action_inspect == "2") { // ====================== SACRIFICE ======================
            // About 20% of the sacrificed card's attack is subtracted from the soulstealer
            int fight_back_value = card_instance.attack * SACRIFICE_FACTOR;

            // If the player would die by trying to sacrifice this creature, skip the function execution
            if (player.health - fight_back_value <= 0) {
              announcer.back("Unable to process action. Sacrificing this creature \033[1;31mkills you\033[0m.");
              continue; // Skip the rest of the code
            }
              
            // Handle sacrifice to get mana in return
            announcer.say(
              format("Sacrificing \033[1;33m{0}\033[0m.   ", card_instance.card_name),1);
            run_load_animation(ANIMATION_INTERVAL + 30);
            cout << endl;
            announcer.say(
              format("Ugh... it fights back against you dealing \033[1;31m{} of damage\033[0m onto your health.   ", fight_back_value),1);
            run_load_animation(ANIMATION_INTERVAL);
            cout << endl;
            announcer.say(format("You earn \033[1;36m{}\033[0m of mana...   ", card_instance.max_hp * 2),1);
            run_load_animation(ANIMATION_INTERVAL + 30);
            cout << endl;
            
            player.sacrifice(card_instance, fight_back_value);
            
          } 

        } else if (bf_action_2 == "2") { // ====================== GO BACK ======================
          announcer.back();
        }

        
      } else if (bf_action == "2") { // ====================== INSPECT BOT'S BATTLEFIELD ======================
        // Title for battlefield cards
        cout << endl;
        announcer.say(format("\033[1;31m{}'s battlefield cards:\033[0m", bot.name));
        cout << endl;

        // Lists all the battlefield cards
        bot.show_cards_list("bf", 0);

        // Player actions regarding battlefield cards
        announcer.say("\n\033[46mYour actions:\033[0m");
        std::string bf_action_2 = announcer.question("1. Go back...");
        announcer.back();
      } else if (bf_action == "3") { // ====================== TAP ALL CARDS ======================
        if (player.battlefield.empty()) {
          announcer.back("\n\033[33mYou don't have cards on the battlefield to tap.\033[0m   ");
          cout << endl;
          continue;
        }

        announcer.say("\n\033[31mAttack move\033[0m | \033[1;33mTapping all cards...\033[0m   ",1);
        run_load_animation(ANIMATION_INTERVAL);
        player.tap_all_cards();
        
      } else if (bf_action == "4") { // ====================== UNTAP ALL CARDS ======================
        if (player.battlefield.empty()) {
          announcer.back("\n\033[33mYou don't have cards on the battlefield to untap.\033[0m   ");
          cout << endl;
          continue;
        }
        announcer.say("\n\033[35mGuard move\033[0m | \033[1;31mUntapping all cards...\033[0m   ",1);
        run_load_animation(ANIMATION_INTERVAL);
        player.untap_all_cards();

      } else if (bf_action == "5") { // ====================== SACRIFICE ALL CARDS ======================
        if (player.battlefield.empty()) {
          announcer.back("\n\033[33mYou don't have cards on the battlefield to sacrifice.\033[0m   ");
          cout << endl;
          continue;
        }

        // Check the amount of health the competitor loses by choosing to sacrifice all their creatures
        int dmg_acc = 0;
        for (Card &c : player.battlefield) {
          dmg_acc += c.attack * 0.2;
        }

        // Skip the sacrifice if it kills the competitor
        if (player.health - dmg_acc <= 0) {
          announcer.back("Unable to process action. Sacrificing all your creatures \033[1;31mkills you\033[0m.");
          continue;
        }

        // Double check if the competitor wants to proceed
        string proceed = announcer.question(format("\nYou will lose \033[1;31m{}\033[0m health points from sacrificing all your creatures, are you sure you want to do this?", dmg_acc));
        if (proceed == "1" || proceed == "yes" || proceed == "y") {
          announcer.say("\n\033[1;33mSacrificing all cards...\033[0m   ",1);
          run_load_animation(ANIMATION_INTERVAL);

          int mana_gained = player.sacrifice_all_cards();
          announcer.say(format("\n\nYour creatures fought back dealing \033[1;31m{0}\033[0m of damage onto your health, but you \033[1;32msurvived\033[0m! You have earned \033[1;36m{1}\033[0m of mana.", dmg_acc, mana_gained));

          announcer.back();

        } else {
          announcer.back();
        }
      }

    /*
      ==============================================================================================
      =                                       END TURN                                             =
      ==============================================================================================
    */

    } else if (command == "3") {
      // Will reset game stats for the bot's new turn
      begin_new_turn(bot, manager, announcer);

      announcer.say(format("\n\033[1;44m{}'s turn, get ready.\033[0m", bot.name));

      // Run bot thinking animation
      announcer.say(format("\n\033[1;31m{}\033[0m is thinking...   ", bot.name), 1);
      run_load_animation(ANIMATION_INTERVAL + 30);
      cout << endl;

      // Card pointers array
      vector<Card*> defenders_arr;
      for (Card &c : bot.battlefield)
        defenders_arr.push_back(&c);

      // Bot plays
      bot.bot_defense_phase(defenders_arr, player);

      // Check if bot died
      game_over = manager.CheckWinner(player, bot);
      if (game_over) break;

      std::vector<Card> hands_copy = bot.hands; // Copy of the competitor's hand vector used to search for creatures to summon
      bot.bot_summoning_phase(hands_copy, player, manager.turn);

      // Check if bot died
      game_over = manager.CheckWinner(player, bot);
      if (game_over) break;

      bot.bot_sacrificing_phase();
      bot.bot_creature_attack_phase();

      // Will reset game stats for the player's new turn
      begin_new_turn(player, manager, announcer);

    /*
      ==============================================================================================
      =                                  CHECK TAPPED CREATURES                                    =
      ==============================================================================================
    */
    } else if (command == "4") {

      if (player.get_tapped_cards().empty()) {
        announcer.back("\033[1;33mNo creatures are tapped at the moment. Going back to the main panel...\033[0m   ");
        continue;
      } else {
        announcer.say("\n\033[1;33m====================");
        announcer.say("= \033[1;32mTAPPED CREATURES\033[1;33m =");
        announcer.say("====================\n");
        for (Card *c : player.get_tapped_cards()) 
          announcer.say(format("\033[1;32mName:\033[0m {}", c->card_name));

        announcer.question("\n1. Go back...\n");
      }


    /*
      ==============================================================================================
      =                                           HELP                                             =
      ==============================================================================================
    */
    } else if (command == "5") {

      cout << endl;

      // Title header
      announcer.say("\033[1;33m=========================");
      announcer.say("= \033[32mMost asked questions: \033[1;33m= ");
      announcer.say("=========================\033[0m");

      cout << endl;

      // Help options
      string help_action = announcer.question("1. What's a soulstealer?\n2. How do I get mana?\n3. How many cards can I put down per turn?\n4. What's the difference between buffs, debuffs and spells?\n5. Commands...\n6. Go back...");

      while (help_action != "6") {
        if (help_action == "1") {
          announcer.say("\nSoulstealer \033[33mare the competitors\033[0m playing the card game. You are one!");
          help_action = announcer.question("\nWhat else can I help you?");
        } else if (help_action == "2") {
          announcer.say("\nSoulstealers steal souls from their own creatures to give them energy. Go to your battlefield when you have at least one creature down so you can \033[33mtry sacrificing it to earn mana\033[0m. However, beware, since they can fight back and attack you!");
          help_action = announcer.question("\nWhat else can I help you?");
          
        } else if (help_action == "3") {
          announcer.say("\nYou can always summon \033[1;33mone of each card\033[0m per turn. There are four types of card in the game: Creatures, Spells, Buffs and Debuffs.");
          help_action = announcer.question("\nWhat else can I help you?");
          
        } else if (help_action == "4") {
          announcer.say("\n\033[1;33m1. Buffs:\033[0m Can increase creatures attack, increase the soulstealer or creature health points and also, counterintuitively, decrease the buffed card's health sometimes.\n\033[1;33m2. Debuffs:\033[0m Always decreases both, but not limited to, health and attack points of the targeted creature.\n\033[1;33m3. Spells:\033[0m Can only be used to attack enemy creatures.");
          help_action = announcer.question("\nWhat else can I help you?");
          
        } else if (help_action == "5") {
          announcer.say("\nInstead of writing \033[32myes\033[0m or \033[31mno\033[0m for every command, you can use \033[32m1\033[0m for \"yes\" and \033[31m0\033[0m for \"no\" commands.");
          help_action = announcer.question("\nWhat else can I help you?");

        } else {
          help_action = announcer.question("\nI didn't understand you, but you can enter \033[33m5\033[0m to go back. What else can I help you?");

        }
      }

      announcer.back();
    /*
      ==============================================================================================
      =                                           QUIT                                             =
      ==============================================================================================
    */
    } else if (command == "6") {
      // Double checking if the player really wants to abandon the game
      cout << "\n\033[1;31m==========================================\n" 
           << "=                Attention               =\n"
           << "==========================================\033[0m"
           << endl;

      string are_you_sure = announcer.question("Are you sure you want to abandon the game?\n(yes or no)");
      if (are_you_sure == "yes" || are_you_sure == "y" || are_you_sure == "1") {
        cout << "\n\033[1;31m===============\n" 
             << "= Surrendered =\n"
             << "===============\033[0m"
             << "\nLeaving the game...\n"
             << endl;
        run_load_animation(ANIMATION_INTERVAL);
        return 0;

      } else {
        announcer.back();
      }
    }

  };  
  
}