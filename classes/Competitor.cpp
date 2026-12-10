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

void Competitor::show_cards_list(std::string src) {
  std::vector<Card> iterator = src == "hands" ? hands : battlefield;

  for (int i = 0; i < iterator.size(); i++) {
    if (src == "hands") {
      std::cout << i + 1 << ". " 
           << "\033[1;33mName: \033[0m" << iterator[i].card_name << " " 
           << "\033[1;33mType: \033[0m" << iterator[i].card_type << " "
           << "\033[1;33mCost: \033[0m" << iterator[i].mana_cost << std::endl;
    } else {
      std::cout << i + 1 << ". " 
           << "\033[1;33mName: \033[0m" << iterator[i].card_name << " " 
           << "\033[1;33mAttack: \033[0m" << iterator[i].attack << " "
           << "\033[1;33mHealth: \033[0m" << iterator[i].hp << " "
           << "\033[1;33mType: \033[0m" << iterator[i].card_type << std::endl;
    }
  }
}