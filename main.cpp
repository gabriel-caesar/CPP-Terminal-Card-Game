#include <iostream>
#include <string>
#include <regex>
#include <ctime>
#include <cstdlib>
#include "utils.h"
#include "classes/Announcer.h"
#include "classes/Competitor.h"

using namespace std;

const int ANIMATION_INTERVAL = 100;


int main()
{
  // Seeding the random number generator once, so random 
  // numbers come differently than the last program execution
  srand(time(0));

  Announcer announcer;
  int startGame = announcer.greet();
  string name;
  Competitor player("");

  while (startGame)
  {

    name = announcer.question("What is your name, adventurer?");

    if (name == "exit") {
      startGame = 0;
    } else {
      player.name = name;
    }

    string draw_cards = announcer.question("Are you ready to draw your cards? (yes or no)");

    if (draw_cards == "yes") {
      run_load_animation(ANIMATION_INTERVAL);
      player.feed_deck();
      for (int i = 0; i < player.deck.cards.size(); i++) {
        cout << player.deck.cards[i].card_name << endl;
      }
    }

  }
  
  return 0;
}