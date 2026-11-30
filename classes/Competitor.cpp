#include "Competitor.h"
#include "Deck.h"
#include "Card.h"
#include <string>
#include <iostream>

Competitor::Competitor(std::string player_name) {
  name = player_name;
  deck = Deck();
  health = 50;
  mana = 100;
  battlefield = {};
  graveyard = {};
  hands = {};
}

void Competitor::feed_deck() {
  deck.create_deck();
}

Card Competitor::search_hands_card(int id) {
  Card found_card = Card("null", 0, 0, 0, "null", 0);

  for (int i = 0; i < hands.size(); i++) {
    if (hands[i].instance_id == id) {
      found_card = hands[i];
      break;
    }
  }
  return found_card;
}

void Competitor::PutCardDown(Card card_obj) {
  std::cout << "Accessed PutCardDown " << card_obj.card_name << std::endl;
}

void Competitor::InspectCard(Card card_obj) {
  // Card name header
  std::cout << "\n\033[1;33m==========================================\n" 
        << "=                " << card_obj.card_name << "               =\n"
        << "==========================================\033[0m"
        << std::endl;

  // Card properties
  std::cout << std::endl;
}