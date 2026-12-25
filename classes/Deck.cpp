#include "../include/rapidjson/document.h"
#include "../include/rapidjson/filereadstream.h"
#include "../utils.h"
#include "Deck.h"
#include <iostream>
#include <fstream>
#include <vector>

void Deck::create_deck() {
  // Open the file for reading
  FILE* fp = fopen("cards_data.json", "r");

  // Checking if the file exists
  if (fp == nullptr) {
    perror("Cards data not found.");
    return;
  }

  // Using a FileReadStream object to read the JSON file data
  char readBuffer[65536];
  rapidjson::FileReadStream is(fp, readBuffer, sizeof(readBuffer));

  // Parsing the JSON data using a Document object
  rapidjson::Document cards_data;
  cards_data.ParseStream(is);

  // Closing the read file
  fclose(fp);

  struct {
    std::vector<char> types = {'c', 's', 'd', 'b'}; // Card types
    std::vector<int> type_index = {9,1,2,4}; // How many of each card exists under the given type
    std::vector<int> iterations = {30,10,5,5}; // Cards to draw for each type
  } card_metadata;

  // Iterates through each column of the card_metadata
  for (int j = 0; j < card_metadata.types.size(); j++) {
    
    for (int i = 0; i < card_metadata.iterations[j]; i++) {
      int card_index = randint(1, card_metadata.type_index[j]); // Ranges from 1 to how many different cards are there under the specified card type
      std::string query = card_metadata.types[j] + std::to_string(card_index); // e.g. `c1`

      // Fetch the random card for the specific type
      Card fetched_card = Card(
        cards_data[query.c_str()]["name"].GetString(),
        cards_data[query.c_str()]["mana_cost"].GetInt(),
        cards_data[query.c_str()]["attack"].GetInt(),
        cards_data[query.c_str()]["hp"].GetInt(),
        cards_data[query.c_str()]["type"].GetString(),
        generate_id(CARD_ID_LENGTH)
      );

      // Insert the fetched card to the end of the deck
      cards.push_back(fetched_card);
    }
    
  }
  
}

int Deck::get_total_cards() {
  return cards.size();
}

/// @brief Draw cards from the deck object.
/// @param n The amount of cards to draw.
/// @return Returns a list of `n` drawn cards.
std::vector<Card> Deck::draw_card(int n) {
  std::vector<Card> cards_drawn_list;
  for (int i = 0; i < n; i++) {
    int card_index = randint(0, cards.size() - 1);
    Card draw_card = cards[card_index];
    cards_drawn_list.push_back(draw_card);
    cards.erase(cards.begin() + card_index);
  }
  return cards_drawn_list;
}