#include "Announcer.h"
#include "../utils.h"
#include <iostream>

int Announcer::greet() {
  std::string response;

  response = question("Greetings, adventurer.\nAre you ready to enter the world of Magic through this terminal?\n(yes or no)");

  // Turning response to lower case
  response = lower(response);

  if (response == "yes") {
    std::cout << "Welcome!\n";
    return 1;
  }
  else {
    std::cout << "Ok, farewell.";
    return 0;
  }

}

std::string Announcer::question(std::string sentence) {
  std::string response;
  std::cout << sentence << std::endl;
  std::cout << "Your response: ";
  std::cin >> response;
  response = lower(response);
  return response;
}

void Announcer::say(std::string sentence) {
  std::cout << sentence << std::endl;
}