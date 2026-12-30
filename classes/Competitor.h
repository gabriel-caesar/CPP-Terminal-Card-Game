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
    std::vector<Card*> get_tapped_cards();

    Card get_hands_card_by_type(std::string card_type, std::vector<Card> hands_copy);
    Card* find_spell_target(Competitor &player, Card &placeholder);
    Card* find_debuff_target(Competitor &player, Card &placeholder);
    Card* find_buff_target(Card &card_obj, Card &placeholder);
    Card search_hands_card(int id);

    int find_card_index(Card card_obj, std::string arr_name);
    int put_creature_down(Card card_obj, std::string arr_name, int dont_check_mana = 0);
    int debuff_creature(Card &card_obj, Card &target);
    int handle_mana(int card_mana_cost, int bot_check = 0);
    int take_damage(int amount);
    int sacrifice_all_cards();

    void bot_defense_phase(std::vector<Card*> defenders_arr, Competitor &player);
    void bot_summoning_phase(std::vector<Card> hands_copy, Competitor &player);
    void show_cards_list(std::string src, int color = 1);
    void sacrifice(Card card_obj, int fight_back_value);
    void discard_creature(Card &card_obj);
    void untap_battlefield_cards();
    void untap_all_cards();
    void heal(int amount);
    void tap_all_cards();
    void feed_deck();
    void buff_creature(Card &card_obj, Card &target);
    void bot_sacrificing_phase();
    void bot_creature_attack_phase();
};