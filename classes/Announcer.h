#pragma once

#include <string>
#include "Competitor.h"
#include "Deck.h"
#include "Card.h"
#include "Announcer.h"
#include "Manager.h"
#include "../additional.h"
#include "../utils.h"

class Announcer {
  public:
    std::string question(std::string sentence, bool long_r = false, bool lower_response = true);
    void say(std::string sentence, int omit_endl = 0);
    int greet();
    int validate_number_choice(std::string str_int);
    void back(std::string overwrite = "");
    int mana_question(Card crd, Competitor cmp, int non_creature);
    int issue_card_down(Card crd, Competitor& cmp, int non_creature = 0);
    std::string issue_inspect_card(Card crd, Manager cmp, std::string inspect_question);
};