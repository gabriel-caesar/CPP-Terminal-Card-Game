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

  // Used to draw the competitor's card accordingly
  struct CardMetadata {
    std::vector<char> types; // Card Types
    std::vector<int> type_index; // How many of each card exists under the given type
    std::vector<int> iterations; // Cards to draw for each type
  };

  CardMetadata card_metadata;
  card_metadata.types = {'c', 'b', 's', 'd'};
  card_metadata.type_index = {13,4,3,5};
  card_metadata.iterations = {30,10,5,5};

  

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

/// @brief Get total amount of cards in the deck.
/// @return Returns the total amount of cards in the deck.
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