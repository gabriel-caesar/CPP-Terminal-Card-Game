#pragma once

#include <vector>
#include "Card.h"

class Deck {
  public:
    std::vector<Card> cards;

    int get_total_cards();
    void create_deck();
    std::vector<Card> draw_card(int n);
};