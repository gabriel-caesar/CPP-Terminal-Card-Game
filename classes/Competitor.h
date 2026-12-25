#pragma once

#include "Deck.h"
#include "../utils.h"
#include "../additional.h"
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>

class Competitor {
  public:
    // Properties
    std::string name;
    std::string stance = "Aggresive"; // Bot use only
    int health;
    int mana;
    int turn_phase = 0; // Bot use only
    int card_sickness = 0; // Limits to putting one card down per turn (1: Creature; 2: Spell; Buff: 3; Debuff: 4)
    Deck deck;
    std::vector<Card> battlefield;
    std::vector<Card> graveyard;
    std::vector<Card> hands;
    
    // Constructor
    Competitor(std::string player_name);

    // Functions
    void feed_deck();
    Card search_hands_card(int id);
    Card get_hands_card_by_type(std::string card_type, std::vector<Card> hands_copy);
    int put_card_down(Card card_obj, std::string arr_name);
    int find_card_index(Card card_obj, std::string arr_name);
    void show_cards_list(std::string src, int color = 1);
    int handle_mana(int card_mana_cost);
    void bot_summoning_phase();
    void heal(int amount);
    int take_damage(int amount);
    void kill_card(Card card_obj);
    void discard_creature(Card &card_obj);
    void sacrifice(Card card_obj, int fight_back_value);
    void bot_defense_phase(std::vector<Card*> defenders_arr, Competitor &player);
    void untap_battlefield_cards();
    int sacrifice_all_cards();
    void tap_all_cards();
    void untap_all_cards();
    std::vector<Card*> get_tapped_cards();
};