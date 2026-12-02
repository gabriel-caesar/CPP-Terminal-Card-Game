#pragma once

#include <string>

extern int CREATURES_TOTAL;
extern int BUFF_TOTAL;
extern int DEBUFF_TOTAL;
extern int SPELL_TOTAL;
extern int DECK_CARDS_TOTAL;
extern int CARD_ID_LENGTH;
extern int ANIMATION_INTERVAL;

std::string lower(std::string word);
std::string neatify_word(std::string word_str, int multiple_word_var = 0);
void run_load_animation(int anim_interval);
int randint(int a, int b);
int generate_id(int length);
