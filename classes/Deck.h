#pragma once

#include <vector>
#include "Card.h"
#include "../include/rapidjson/rapidjson.h"
#include "../include/rapidjson/document.h"

class Deck {
  public:
    std::vector<Card> cards;

    int get_total_cards();
    void create_deck();
    std::vector<Card> draw_card(int n);
    Card get_card_by_name(std::string c_name);

};