#pragma once

#include <string>

extern int CREATURES_TOTAL;
extern int BUFF_TOTAL;
extern int DEBUFF_TOTAL;
extern int SPELL_TOTAL;
extern int DECK_CARDS_TOTAL;

std::string lower(std::string word);
void run_load_animation(int anim_interval);
int randint(int a, int b);