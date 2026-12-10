#pragma once

#include "Deck.h"
#include <string>
#include <vector>

class Competitor {
  public:
    // Properties
    std::string name;
    int health;
    int mana;
    Deck deck;
    std::vector<Card> battlefield;
    std::vector<Card> graveyard;
    std::vector<Card> hands;
    
    // Constructor
    Competitor(std::string player_name);

    // Functions
    void feed_deck();
    Card search_hands_card(int id);
    void PutCardDown(Card card_obj);
    void show_cards_list(std::string src);
};