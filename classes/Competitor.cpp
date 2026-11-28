#include "Competitor.h"
#include "Deck.h"

#include <string>

Competitor::Competitor(std::string player_name) {
  name = player_name;
  deck = Deck();
}

void Competitor::feed_deck() {
  deck.create_deck();
}