#pragma once

#include <string>
#include <vector>

extern int CREATURES_TOTAL;
extern int BUFF_TOTAL;
extern int DEBUFF_TOTAL;
extern int SPELL_TOTAL;
extern int DECK_CARDS_TOTAL;
extern int CARD_ID_LENGTH;
extern int ANIMATION_INTERVAL;
extern int N_START_CARDS;
extern std::vector<int> GRID_DIMENSIONS;

std::string lower(std::string word);
std::string neatify_word(std::string word_str, int multiple_word_var = 0);
std::string get_card_initials(std::string full_card_name);
void run_load_animation(int anim_interval, int anim_duration = 5);
int randint(int a, int b);
int generate_id(int length);
