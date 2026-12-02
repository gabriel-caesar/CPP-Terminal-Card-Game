#include "Announcer.h"
#include "../utils.h"
#include <iostream>
#include <regex>
#include <format>

int Announcer::greet() {
  std::string response;

  say("\n\033[1;36m==========================================================");
  say("=                 \033[31mSOULSTEALER CARD GAME                  \033[1;36m=");
  say("==========================================================\033[0m");
  response = question("\nGreetings, adventurer.\nAre you ready to play the \033[1;31mSoulstealer\033[0m through this terminal?\n(yes or no)\n", false);

  // Turning response to lower case
  response = lower(response);

  if (response == "yes" || response == "y" || response == "1") {
    std::cout << "Welcome!\n" << std::endl;
    return 0;
  }
  else {
    std::cout << "Ok, farewell.";
    return 1;
  }

}

std::string Announcer::question(std::string sentence, bool long_r, bool lower_response) {
  std::string response;
  std::cout << sentence << std::endl;
  std::cout << "\033[36mYour response: \033[0m"; // Cyan text color

  if (long_r) std::getline(std::cin, sentence);
  else std::cin >> response;

  if (lower_response)
    response = lower(response);
  return response;
}

void Announcer::say(std::string sentence) {
  std::cout << sentence << std::endl;
}

/// Validates if the str_int is a single digit without any whitespaces, letters or extra symbols.
int Announcer::validate_number_choice(std::string str_int) {
  if (std::regex_match(str_int, std::regex("^\\d$")))
    return 1;
  else
    return 0;
}

/// Goes back to the main game panel
void Announcer::back(std::string overwrite) {
  std::string msg = "\n\033[46mGoing back to the main panel\033[0m\n";
  if (overwrite != "") msg = overwrite;
  say(msg);
  run_load_animation(ANIMATION_INTERVAL);
}

/// Will validate if the user really wants to put
/// the desired card down specially by comparing 
/// the amount of mana to be lost.
int Announcer::validate_card_down(Card card_obj, Competitor player) {

  std::cout << "\nMana calculation: \033[31m" << player.mana
        << " - " << card_obj.mana_cost
        << "\033[0m = \033[1;32m" << player.mana - card_obj.mana_cost << "\033[0m" << std::endl;
  std::string msg = std::format("Are you sure you want to put \033[33m{}\033[0m down?\n(yes or no)", card_obj.card_name);
  std::string validate = question(msg);
  if (validate == "yes" || validate == "y" || validate == "1")
    return 1;
  else
    return 0;
}