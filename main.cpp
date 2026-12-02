#include <iostream>
#include <string>
#include <regex>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include "utils.h"
#include "classes/Announcer.h"
#include "classes/Competitor.h"
#include "classes/Manager.h"

using namespace std;

const int N_START_CARDS = 7;

int main()
{
  // Seeding the random number generator once, so random 
  // numbers come differently than the last program execution
  srand(time(0));

  // Instantiating classes
  Announcer announcer;
  Competitor player("");
  Competitor bot("bot");
  Manager manager;

  // Program boot up question
  int should_exit = announcer.greet();
  if (should_exit) return 0;
  
  // Get the user name
  string name;
  name = announcer.question("What is your name, adventurer?", false, false);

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

  do {
    
    announcer.say("\n\033[1;33m================================================================\033[0m");
    cout 
         << "\033[1;33m=\033[0m" << setw(20) << right << "\033[1;32mHP: \033[0m" << player.health << " " 
         << "\033[1;32mHands: \033[0m" << player.hands.size() << " "
         << "\033[1;32mMana: \033[0m" << player.mana << " "
         << "\033[1;32mDeck: \033[0m" << player.deck.get_total_cards() << " "
         << "\033[1;32mBattlefield: \033[0m" << player.battlefield.size() 
         << setw(20) << right << " \033[1;33m=\033[0m" << endl;
    announcer.say("\033[1;33m================================================================\033[0m\n");
    
    cout << "\033[1;34m" << player.name << "\033[0m"
         << "'s turn, ready yourself.\n" << endl;
    command = announcer.question("1. Check your hands...\n2. Check the battlefield...\n3. Surrender...\n");

    if (command == "1") {
      cout << endl;
      for (int i = 0; i < player.hands.size(); i++) {
        cout << i + 1 << ". " 
             << "\033[1;33mName: \033[0m" << player.hands[i].card_name << " " 
             << "\033[1;33mType: \033[0m" << player.hands[i].card_type << " "
             << "\033[1;33mCost: \033[0m" << player.hands[i].mana_cost << endl;
      }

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
        while(!is_validated) {
          card_choice_index = announcer.question("\033[1;31mAttention!\033[0m - Couldn't find the desired card. Your answer should be one number alone. If you want to go back to the next panel, select a valid card and then go back.");
          is_validated = announcer.validate_number_choice(card_choice_index);
        }

        // Get the card by the index (subtract 1) from the competitor's hands
        Card card_instance = player.hands[std::stoi(card_choice_index) - 1];

        // Handling which function to call depending if the 
        // user wants to inspect or put down the card
        if (action == "inspect") {
          player.InspectCard(card_instance);
          announcer.say("\n\033[46mYour actions:\033[0m");
          string action_inspect = announcer.question("1. Put card down...\n2. Go back...");

          if (action_inspect == "1") {

            // Enter PutCardDown() function, waiting for the user validation
            // to proceed to deploy the card onto the battlefield
            int validation = announcer.validate_card_down(card_instance, player);
            if (validation) {
              player.PutCardDown(card_instance);
              cout << "\n\033[44mDeploying\033[0m " << card_instance.card_name << "..." << endl;
              run_load_animation(ANIMATION_INTERVAL);
            } else {
              announcer.back();
            }

          } else {
            announcer.back();
          }
          
        } else {

          // Enter PutCardDown() function, waiting for the user validation
          // to proceed to deploy the card onto the battlefield
          int validation = announcer.validate_card_down(card_instance, player);
          if (validation) {
            player.PutCardDown(card_instance);
            cout << "\n\033[44mDeploying\033[0m " << card_instance.card_name << "..." << endl;
            run_load_animation(ANIMATION_INTERVAL);
          } else {
            announcer.back();
          }
        };

      } else {
        announcer.back();
      }

    } else if (command == "2") {
      cout << "Not implemented yet\n" << endl;
    } else if (command == "3") {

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