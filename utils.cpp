#include "utils.h"
#include <windows.h>
#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <vector>

using namespace std;

int CREATURES_TOTAL = 9;
int N_START_CARDS = 7;
int BUFF_TOTAL = 4;
int DEBUFF_TOTAL = 1;
int SPELL_TOTAL = 1;
int DECK_CARDS_TOTAL = 50;
int CARD_ID_LENGTH = 6;
int ANIMATION_INTERVAL = 50;
vector<int> GRID_DIMENSIONS = {10,50};
int TOLERANCE_AGAINST_PLAYER_CREATURES = 3;
int BUFF_SELF_TOLERANCE = 50;
int MIN_MANA_TO_SACRIFICE = 15;
float SACRIFICE_FACTOR = 0.5;

string lower(string word) {

  for (int i = 0; i < word.length(); i++)
    word[i] = tolower(word[i]);

  return word;
};

void run_load_animation(int anim_interval, int anim_duration) {
  for (int i = 0; i < anim_duration; i++) {
    Sleep(anim_interval);
    cout << "\b\\" << flush;
    Sleep(anim_interval);
    cout << "\b|" << flush;
    Sleep(anim_interval);
    cout << "\b/" << flush;
    Sleep(anim_interval);
    cout << "\b-" << flush;
  }
}

int randint(int a, int b) {
  // Generates a random number 
  // range from a to b inclusive
  int randomNum = rand() % (b - a + 1) + a;
  return randomNum;
}

int generate_id(int length) {
  string placeholder = ""; // Helps to concatenate random integers
  for (int i = 0; i < length; i++) {
    int random_n = randint(0, length);
    placeholder += to_string(random_n);
  }
  int id = stoi(placeholder); // Convert the placeholder str to int
  return id;
}

string neatify_word(string word_str, int multiple) {
  std::string neat_word = word_str;

  // Single word
  if (!multiple) {
    for (int i = 0; i < word_str.length(); i++) {
      if (i == 0) neat_word[i] = toupper(word_str[i]);
      else neat_word[i] = tolower(word_str[i]);
    }
  }
  return neat_word;
}

std::string get_card_initials(std::string full_card_name) {
  std::string initials = "";
  initials += full_card_name[0];
  for (int i = 0; i < full_card_name.length(); i++) {
    if (full_card_name[i] == ' ') {
      initials+= full_card_name[i+1];
    }
  }

  return initials;
}