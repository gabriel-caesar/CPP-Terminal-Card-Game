#include "Announcer.h"
#include <iostream>
#include <regex>
#include <format>

int Announcer::greet() {
  std::string response;

  say("\n\033[1;36m==========================================================");
  say("=                 \033[31mSOULSTEALER CARD GAME                  \033[1;36m=");
  say("==========================================================\033[0m");
  response = question("\nGreetings, adventurer.\nAre you ready to play the \033[1;31mSoulstealer\033[0m through this terminal?\n(yes or no)\n", true);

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

  if (long_r) {
    // std::cin.ignore(); // Prevents new line characters from feeding the getline() function
    std::getline(std::cin, response);
  } else {
    std::cin >> response;
  } 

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
  std::string msg = "\n\033[46mGoing back to the main panel\033[0m ";
  if (overwrite != "") msg = overwrite;
  say(msg);
  run_load_animation(ANIMATION_INTERVAL);
}

/// @brief Shows the user the mana calculation upon choosing to put `crd` down.
/// @param crd The instantiated card to be inspected.
/// @param cmp Either the user or the A.I. being played against.
/// @return The final decision after acknowledging the mana cost.
int Announcer::calculate_mana_lost(Card crd, Competitor cmp) {

  std::cout << "\nMana calculation: \033[31m" << cmp.mana
        << " - " << crd.mana_cost
        << "\033[0m = \033[1;32m" << cmp.mana - crd.mana_cost << "\033[0m" << std::endl;
  std::string msg = std::format("Are you sure you want to put \033[33m{}\033[0m down?\n(yes or no)", crd.card_name);
  std::string validate = question(msg);
  if (validate == "yes" || validate == "y" || validate == "1")
    return 1;
  else
    return 0;
}

/// @brief Draws the inspected card onto the terminal, display possible actions
/// @brief and awaits for the user response.
/// @param crd The instantiated card to be inspected.
/// @param cmp Either the user or the A.I. being played against.
/// @return The decision to put down the card being inspected or go back to the main panel.
void Announcer::issue_card_down(Card crd, Competitor& cmp) {
  // Enter PutCardDown() function, waiting for the user validation
  // to proceed to deploy the card onto the battlefield
  int final_choice = calculate_mana_lost(crd, cmp);

  if (final_choice) {
    cmp.PutCardDown(crd);
    std::cout << "\n\033[44mDeploying\033[0m " << crd.card_name << "... ";
    run_load_animation(ANIMATION_INTERVAL);
  } else {
    back();
  }
}

/// @brief Draws the inspected card onto the terminal, display possible actions
/// @brief and awaits for the user response.
/// @param crd The instantiated card to be inspected.
/// @param cmp Either the user or the A.I. being played against.
/// @param inspect_question Question asked to the user on the terminal.
/// @return The decision to put down the card being inspected or go back to the main panel.
std::string Announcer::issue_inspect_card(Card crd, Manager mng, std::string inspect_question) {
  mng.InspectCard(crd);
  say("\n\033[46mYour actions:\033[0m");
  std::string action_inspect = question(inspect_question);

  return action_inspect;
}