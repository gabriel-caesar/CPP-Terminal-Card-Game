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
  // Returns 1 to indicate card sickness
  if (cmp.card_sickness >= 1)
    return 1;

  int final_choice = anc.issue_card_down(card_instance, cmp);
  if (final_choice) {
    int success = cmp.put_card_down(card_instance, "hands");
    
    if (success) {
      cmp.card_sickness++;
      anc.say(format("\n\033[44mSummoning\033[0m {}... ", card_instance.card_name), 1);
      run_load_animation(ANIMATION_INTERVAL);
      cout << endl;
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
int put_castable_down(Card &card_instance, Competitor &cmp, Competitor &cmp_2, Announcer &anc) {
  // Return different numbers in regards to the card type sickness
  if (cmp.card_sickness == 2 && card_instance.card_type == "Spell")
    return 1;
  else if (cmp.card_sickness == 3 && card_instance.card_type == "Buff")
    return 2;
  else if (cmp.card_sickness == 4 &&  card_instance.card_type == "Debuff")
    return 3;

  int final_choice = anc.issue_card_down(card_instance, cmp, 1);

  if (final_choice) {

    cout << endl; // New line separator before any casting option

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
        cmp.card_sickness++; // Updating sickness 
        run_load_animation(ANIMATION_INTERVAL, 15);
        return 0; // Stop the function execution
      }

      // Check if the indexed card is in the battlefield's bounds
      int bf_index = stoi(c_index_n) - 2;
      while (bf_index >= cmp.battlefield.size()) {
        c_index_n = anc.question("Index out of bounds, try again:");
        bf_index = stoi(c_index_n) - 2;
      }

      // Buff feedback
      Card &c = cmp.battlefield[bf_index];
      anc.say(format("Buffing health points: \033[1;31m{0} + {1}\033[0m = \033[1;32m{2}\033[0m   ", 
        c.hp, card_instance.hp, c.hp + card_instance.hp), 1);
      anc.say(format("Buffing attack points: \033[1;31m{0} + {1}\033[0m = \033[1;32m{2}\033[0m   ",
        c.attack, card_instance.attack, c.attack + card_instance.attack), 1);
      if (card_instance.hp) c.heal(card_instance.hp); // Buff health
      if (card_instance.attack) c.attack += card_instance.attack; // Buff attack
      cmp.card_sickness++; // Updating sickness 
      run_load_animation(ANIMATION_INTERVAL, 15);

    // ================================================ CAST DEBUFF ================================================
    } else if (card_instance.card_type == "Debuff") {
      anc.say(format("1. \033[1;33mCast on \033[1;31m{}\033[0m", cmp_2.name));

      if (cmp_2.battlefield.size() > 0) 
        for (int i = 0; i < cmp_2.battlefield.size(); i++) {
          Card &c = cmp_2.battlefield[i];
          anc.say(format("{0}. \033[1;33mCast on\033[0m {1}", i+2, c.card_name));
        }

      // Player buff actions
      anc.say("\n\033[46mYour actions:\033[0m");
      std::string c_index_n = anc.question("Select a card by its index number:");

      // Go back to main panel for when user types 0
      if (stoi(c_index_n) == 0) {
        anc.back();
        return 0;
      } else if (stoi(c_index_n) == 1) { // Cast on enemy soulstealer
        int cmp_died;
        anc.say(format("Debuffing health points: \033[1;33m{0} + {1}\033[0m = \033[1;31m{2}\033[0m   ", 
        cmp_2.health, card_instance.hp, cmp_2.health + card_instance.hp), 1);       
        
        if (card_instance.hp) cmp_2.take_damage(card_instance.hp); // Attack health
        cmp.card_sickness++; // Updating sickness 
        run_load_animation(ANIMATION_INTERVAL, 15);
        if (cmp_died) anc.say(format("\n{} \033[1;41mdied...\033[0m", cmp_2.name));
        return 0; // Stop the function execution
      }

      // Check if the indexed card is in the battlefield's bounds
      int bf_index = stoi(c_index_n) - 2;
      while (bf_index >= cmp_2.battlefield.size()) {
        c_index_n = anc.question("Index out of bounds, try again:");
        bf_index = stoi(c_index_n) - 2;
      }

      Card &c = cmp_2.battlefield[bf_index]; int died = 0;
      anc.say(format("Debuffing health points: \033[1;33m{0} + {1}\033[0m = \033[1;31m{2}\033[0m   ", 
        c.hp, card_instance.hp, c.hp + card_instance.hp), 1);
      anc.say(format("Debuffing attack points: \033[1;33m{0} + {1}\033[0m = \033[1;31m{2}\033[0m   ",
        c.attack, card_instance.attack, c.attack + card_instance.attack), 1);
      if (card_instance.hp) died = c.take_damage(card_instance.hp); // Debuff health
      if (card_instance.attack) c.attack -= card_instance.attack; // Debuff attack
      cmp.card_sickness++; // Updating sickness 
      run_load_animation(ANIMATION_INTERVAL, 15);
      
      // If card died from the debuff
      if (died) {
        anc.say(format("\n\n\033[1;41{} mdied...\033[0m", c.card_name));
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
        cmp.card_sickness++; // Updating sickness 
        run_load_animation(ANIMATION_INTERVAL, 15);
        if (cmp_died) anc.say(format("\n\n\033[1;41m{} died...\033[0m", cmp_2.name));
        return 0; // Stop the function execution
      }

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
      run_load_animation(ANIMATION_INTERVAL, 15);
      
      // If card died from the spell
      if (died) {
        anc.say(format("\n\n\033[1;41m{} died...\033[0m", c.card_name));
        cmp_2.discard_creature(c);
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
void begin_new_turn(Competitor &cmp, Manager &mgr) {
  mgr.turn++;
  Card drawn_card = cmp.deck.draw_card(1)[0];
  cmp.hands.push_back(drawn_card);
  cmp.card_sickness = 0;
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
    
    // Player status bar
    announcer.say("\n\033[1;33m================================================================================================================================\033[0m");
    cout 
        // Player stats display 
         << "\033[1;33m=\033[0m" << setw(20) << right << "\033[1;32mHP: \033[0m" << player.health << " " 
         << "\033[1;32mHands: \033[0m" << player.hands.size() << " "
         << "\033[1;32mMana: \033[0m" << player.mana << " "
         << "\033[1;32mDeck: \033[0m" << player.deck.get_total_cards() << " "
         << "\033[1;32mBattlefield: \033[0m" << player.battlefield.size()

         // Turn display
         << "     \033[1;33m||\033[0m" 
         << format("\033[1;34m{}\033[0m", manager.turn) 
         << "\033[1;33m||\033[0m     " 

         // Bot stats display
        << "\033[1;31mHP: \033[0m" << bot.health << " " 
         << "\033[1;31mHands: \033[0m" << bot.hands.size() << " "
         << "\033[1;31mMana: \033[0m" << bot.mana << " "
         << "\033[1;31mDeck: \033[0m" << bot.deck.get_total_cards() << " "
         << "\033[1;31mBattlefield: \033[0m" << bot.battlefield.size()

         << setw(20) << right << " \033[1;33m=\033[0m" << endl;
    announcer.say("\033[1;33m================================================================================================================================\033[0m\n");

    // Bot provoke lines
    announcer.say(
      format("\033[1;31m{0}\033[0m says: {1}\n", bot.name, provoke_lines[randint(0, provoke_lines.size() - 1)])
    );

    announcer.say(format("\033[1;34m{}\033[0m's turn, ready yourself.\n", player.name));

    command = announcer.question("1. Check your hands...\n2. Check the battlefield...\n3. End turn...\n4. Surrender...\n");


    /*
      ==============================================================================================
      =                                    CHECK YOUR HANDS                                        =
      ==============================================================================================
    */

    if (command == "1") {
      cout << endl;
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
          card_choice_index = announcer.question("\033[1;31mAttention!\033[0m - Couldn't find the desired card. Your answer should be one number alone. If you want to go back to the next panel, select a valid card and then go back.\n");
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
              int sick = put_creature_down(card_instance, player, announcer);
              if (sick) announcer.say("\033[1;31mCreature sickness\033[0m | Can't summon more creatures this turn.", 1);
              run_load_animation(ANIMATION_INTERVAL + 30);
            } else {
              int sick = put_castable_down(card_instance, player, bot, announcer);
              cout << "\nsick: " << sick << endl;
              if (sick) announcer.say(
                format("\033[1;31m{0} sickness\033[0m | Can't summon more {1}s this turn.",
                card_instance.card_type, lower(card_instance.card_type))
              ), 1;
              run_load_animation(ANIMATION_INTERVAL + 30);
            }

          } else {
            announcer.back();
          }
          
        } else {

          // Check what type of card will be summoned: castable or creature
          if (card_instance.card_type == "Creature") {
            int sick = put_creature_down(card_instance, player, announcer);
            cout << "\nsick: " << sick << endl;
            if (sick) announcer.say("\033[1;31mCreature sickness\033[0m | Can't summon more creatures this turn.", 1);
            run_load_animation(ANIMATION_INTERVAL);
          } else {
            int sick = put_castable_down(card_instance, player, bot, announcer);
            cout << "\nsick: " << sick << endl;
            if (sick) announcer.say(
              format("\033[1;31m{0} sickness\033[0m | Can't summon more {1}s this turn.",
              card_instance.card_type, lower(card_instance.card_type)), 1
            );
            run_load_animation(ANIMATION_INTERVAL);
          }
          
        };

      } else {
        announcer.back();
      }

    /*
      ==============================================================================================
      =                                  CHECK YOUR BATTLEFIELD                                    =
      ==============================================================================================
    */

    } else if (command == "2") {
      // Double checking if the player really wants to abandon the game
      cout << "\n\033[1;33m=======================================================\n" 
           << "=                     BATTLEFIELD                     =\n"
           << "=======================================================\033[0m"
           << endl;
      manager.DrawBattlefield(player.battlefield, bot.battlefield);

      // Actions
      string bf_action = announcer.question("\n1. Inspect own battlefield cards...\n2. Check enemy's cards\n3. Go back...");

      if (bf_action == "1") {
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
        
        if (bf_action_2 == "1") {
          std::string card_choice_index = announcer.question("\nSelect a card by its index number: ");

          // Handling the special case when the user chooses 0
          // For some reason the program would crash if not handled like so
          if (card_choice_index == "0") continue;
          
          // Validate if the card index selected exists in the competitor's hands
          int is_validated = announcer.validate_number_choice(card_choice_index);
          while(!is_validated || std::stoi(card_choice_index) > player.hands.size()) {
            card_choice_index = announcer.question("\033[1;31mAttention!\033[0m - Couldn't find the desired card. Your answer should be one number alone. If you want to go back to the next panel, select a valid card and then go back.\n");
            is_validated = announcer.validate_number_choice(card_choice_index);
          }
          
          // Get the card by the index (subtract 1) from the competitor's hands
          Card card_instance = player.hands[std::stoi(card_choice_index) - 1];
          
          // Handling which function to call depending if the 
          // user wants to inspect or put down the card
          manager.InspectCard(card_instance);
          announcer.say("\n\033[46mYour actions:\033[0m");
          string action_inspect = announcer.question("1. Attack...\n2. Sacrifice...\n3. Go back...");
        }

        
      } else if (bf_action == "2") {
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
      }

    /*
      ==============================================================================================
      =                                       END TURN                                             =
      ==============================================================================================
    */

    } else if (command == "3") {
      manager.turn += 1;
      // Will reset game stats for the bot's new turn
      begin_new_turn(bot, manager);

      announcer.say(format("\n\033[1;44m{}'s turn, get ready.\033[0m", bot.name));

      // Run bot thinking animation
      announcer.say(format("\n\033[1;31m{}\033[0m is thinking... ", bot.name), 1);
      run_load_animation(ANIMATION_INTERVAL + 30);


      if (!bot.card_sickness) {
        bot.bot_plays();
      }

      // Will reset game stats for the player's new turn
      begin_new_turn(player, manager);

    /*
      ==============================================================================================
      =                                           QUIT                                             =
      ==============================================================================================
    */
    } else if (command == "4") {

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


