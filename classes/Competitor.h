#pragma once

#include "Deck.h"
#include <string>

class Competitor {
  public:
    // Properties
    std::string name;
    Deck deck;
    int health = 20;
    
    // Constructor
    Competitor(std::string player_name);

    // Functions
    void feed_deck();
};