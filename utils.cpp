#include "utils.h"
#include <windows.h>
#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>

using namespace std;

int CREATURES_TOTAL = 9;
int BUFF_TOTAL = 4;
int DEBUFF_TOTAL = 1;
int SPELL_TOTAL = 1;
int DECK_CARDS_TOTAL = 50;

string lower(string word) {

  for (int i = 0; i < word.length(); i++)
    word[i] = tolower(word[i]);

  return word;
};

void run_load_animation(int anim_interval) {
  for (int i = 0; i < 5; i++) {
    Sleep(anim_interval);
    std::cout << "\b\\" << std::flush;
    Sleep(anim_interval);
    std::cout << "\b|" << std::flush;
    Sleep(anim_interval);
    std::cout << "\b/" << std::flush;
    Sleep(anim_interval);
    std::cout << "\b-" << std::flush;
  }
}

int randint(int a, int b) {
  // Generates a random number 
  // range from a to b inclusive
  int randomNum = rand() % (b - a + 1) + a;
  return randomNum;
}