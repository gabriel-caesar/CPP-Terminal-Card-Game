#pragma once

#include "Card.h"
#include <vector>

class Manager {
  public:
    std::vector<Card> clash_queue; // Used to store creatures that will be attacking the opponent competitor
    int turn = 1;

    void DrawBattlefield(std::vector<Card> c1_bf, std::vector<Card> c2_bf);
    void InspectCard(Card card_obj);
    int FindCardIndex(Card card_obj);
};