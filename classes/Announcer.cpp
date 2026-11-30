#include "Announcer.h"
#include "../utils.h"
#include <iostream>
#include <regex>

int Announcer::greet() {
  std::string response;

  response = question("\nGreetings, adventurer.\nAre you ready to play the RPG Card Game through this terminal?\n(yes or no)\n", false);

  // Turning response to lower case
  response = lower(response);

  if (response == "yes") {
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