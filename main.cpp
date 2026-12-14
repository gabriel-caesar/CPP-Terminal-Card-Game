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

int main()
{
  // Seeding the random number generator once, so random 
  // numbers come differently than the last program execution
  srand(time(0));

  vector<string> random_bot_names = { 
    "Arthas", 
    "Nicol Bolas",
    "Ner'zul",
    "Thanos",
    "Illidan",
    "Tormentum",
    "Magtheridon",
    "Balanar",
  };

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
    cout << "\n\033[44mDrawing cards...\033[0m  ";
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

  do {
    
    // Player status bar
    announcer.say("\n\033[1;33m================================================================\033[0m");
    cout 
         << "\033[1;33m=\033[0m" << setw(20) << right << "\033[1;32mHP: \033[0m" << player.health << " " 
         << "\033[1;32mHands: \033[0m" << player.hands.size() << " "
         << "\033[1;32mMana: \033[0m" << player.mana << " "
         << "\033[1;32mDeck: \033[0m" << player.deck.get_total_cards() << " "
         << "\033[1;32mBattlefield: \033[0m" << player.battlefield.size() 
         << setw(20) << right << " \033[1;33m=\033[0m" << endl;
    announcer.say("\033[1;33m================================================================\033[0m\n");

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
        std::string card_choice_index = announcer.question("\nSelect a card by their index number: ");
        int is_validated = announcer.validate_number_choice(card_choice_index);

        // Validate if the card index selected exists in the competitor's hands
        while(!is_validated || std::stoi(card_choice_index) > player.hands.size()) {
          card_choice_index = announcer.question("\033[1;31mAttention!\033[0m - Couldn't find the desired card. Your answer should be one number alone. If you want to go back to the next panel, select a valid card and then go back.");
          is_validated = announcer.validate_number_choice(card_choice_index);
        }

        // Get the card by the index (subtract 1) from the competitor's hands
        Card card_instance = player.hands[std::stoi(card_choice_index) - 1];

        // Handling which function to call depending if the 
        // user wants to inspect or put down the card
        if (action == "inspect") {
          std::string action_inspect = announcer.issue_inspect_card(card_instance, manager, "1. Put card down...\n2. Go back...");

          if (action_inspect == "1") {
            
            // Makes sure the player made the right choice
            // on which card to put down
            int final_choice = announcer.issue_card_down(card_instance, player);
            if (final_choice) {
              int success = player.put_card_down(card_instance);

              if (success) {
                announcer.say(format("\n\033[44mDeploying\033[0m {}...", card_instance.card_name));
                run_load_animation(ANIMATION_INTERVAL);
              } else {
                announcer.say(format("\n\033[41mUnable to summon {} due to insufficient mana...\033[0m", card_instance.card_name));
                announcer.back();
              }
            }

          } else {
            announcer.back();
          }
          
        } else {

          // Makes sure the player made the right choice
          // on which card to put down
          int final_choice = announcer.issue_card_down(card_instance, player);
          if (final_choice) {
            int success = player.put_card_down(card_instance);
            
            if (success) {
              announcer.say(format("\n\033[44mDeploying\033[0m {}...", card_instance.card_name));
              run_load_animation(ANIMATION_INTERVAL);
            } else {
              announcer.say(format("\n\033[41mUnable to summon {} due to insufficient mana...\033[0m", card_instance.card_name));
              run_load_animation(ANIMATION_INTERVAL);
            }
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
          announcer.say("\n\033[44mNo cards found on your battlefield...\033[0m\n");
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
          std::string card_choice_index = announcer.question("\nSelect a card by their index number: ");
          int is_validated = announcer.validate_number_choice(card_choice_index);
  
          // Validate if the card index selected exists in the competitor's hands
          while(!is_validated || std::stoi(card_choice_index) > player.hands.size()) {
            card_choice_index = announcer.question("\033[1;31mAttention!\033[0m - Couldn't find the desired card. Your answer should be one number alone. If you want to go back to the next panel, select a valid card and then go back.");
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
      // Increment the turn
      manager.turn++;

      announcer.say(format("\n\033[1;44m{}'s turn, get ready.\033[0m", bot.name));

      // Run bot thinking animation
      announcer.say(format("\n\033[1;31m{}\033[0m is thinking... ", bot.name));
      run_load_animation(ANIMATION_INTERVAL + 30);

      /*
        Check if it is possible to put down a creature
          - Try putting the strongest card.
          - If no creature available, go by order:
          - Creature, spell, buff & debuff.
      */

      if (!bot.card_sickness) {

        bot.bot_plays();

      }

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

  } while (lower(command) != "quit" || lower(command) != "q");  
  
  return 0;
}

/*
- Refactored code regarding summoning cards
- Cards are now put down through the main file: main.cpp
- Create a dedicated function to check sufficient mana to summon cards
- Began to implement the bot behavior
- The bot can now deploy creatures through a recursive behavior
- Added provoke and summon lines to the bot
- Added real names to the bot
- Checking the battlefield now shows the enemies' cards as well
*/