#pragma once

#include <string>

class Announcer {
  public:
    std::string question(std::string sentence, bool long_r = false, bool lower_response = true);
    void say(std::string sentence);
    int greet();
    int validate_number_choice(std::string str_int);
};