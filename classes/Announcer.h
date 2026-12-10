#pragma once

#include <string>
#include "Card.h"
#include "Competitor.h"
#include "Manager.h"
#include "../utils.h"

class Announcer {
  public:
    std::string question(std::string sentence, bool long_r = false, bool lower_response = true);
    void say(std::string sentence);
    int greet();
    int validate_number_choice(std::string str_int);
    void back(std::string overwrite = "");
    int calculate_mana_lost(Card crd, Competitor cmp);
    void issue_card_down(Card crd, Competitor& cmp);
    std::string issue_inspect_card(Card crd, Manager cmp, std::string inspect_question);
};