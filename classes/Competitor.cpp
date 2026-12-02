#include "Competitor.h"
#include "Deck.h"
#include "Card.h"
#include <string>
#include <iostream>
#include <iomanip>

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
  // Takes the card_obj from the player.hands
  // and moves it to player.battlefield
  int card_index = 0;
  for (int i = 0; i < hands.size(); i++) {
    if (hands[i].instance_id == card_obj.instance_id)
      card_index = i;
  }

  hands.erase(hands.begin() + card_index);
  battlefield.push_back(card_obj);
  mana -= card_obj.mana_cost;

}

void Competitor::InspectCard(Card card_obj) {
  // Creating the card name header based on the name length
  std::string header_art = "====";
  for (int i = 0; i < card_obj.card_name.length(); i++) 
    header_art += "=";
  
  // Drawing the card header name
  std::cout << "\n\033[1;33m" << header_art << std::endl 
        << "=\033[0;32m " << card_obj.card_name << " \033[1;33m=" << std::endl
        << header_art << "\033[0m"  
        << std::endl;

  // Card properties
  std::cout << "\033[1;33mAttack: \033[0m" << card_obj.attack << std::endl 
            << "\033[1;33mHealth: \033[0m" << card_obj.hp << std::endl
            << "\033[1;33mCost: \033[0m" << card_obj.mana_cost << std::endl
            << "\033[1;33mID: \033[0m" << card_obj.instance_id << std::endl
            << "\033[1;33mType: \033[0m" << card_obj.card_type << std::endl;

  
}