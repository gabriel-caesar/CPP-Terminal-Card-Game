#pragma once

#include "Card.h"
#include "Competitor.h"
#include "../utils.h"
#include <vector>

class Manager {
  public:
    std::vector<Card> clash_queue; // Used to store creatures that will be attacking the opponent competitor
    int turn = 1;

    void DrawBattlefield(std::vector<Card> c1_bf, std::vector<Card> c2_bf);
    void DrawStatusBar(Competitor &cmp1, Competitor &cmp2);
    void InspectCard(Card card_obj);
    int FindCardIndex(Card card_obj);
    int CheckWinner(Competitor &cmp1, Competitor &cmp2);
};