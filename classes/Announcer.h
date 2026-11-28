#pragma once

#include <string>

class Announcer {
  public:
    std::string question(std::string sentence);
    void say(std::string sentence);
    int greet();
};