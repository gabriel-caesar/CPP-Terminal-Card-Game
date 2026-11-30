#pragma once

#include "Card.h"
#include <vector>

class Manager {
  public:
    std::vector<std::string> combat_log;
    int turn;
};