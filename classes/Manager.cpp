#include "Manager.h"
#include <iostream>
#include <iomanip>
#include <format>

using namespace std;

const int BF_PLAYER_ROW = 7;
const int BF_PLAYER_CARDS_STATS_ROW = 8;
const int BF_BOT_CARDS_STATS_ROW = 1;
const int BF_BOT_ROW = 2;

/// Draws a grid to graphically represent the battlefield
void Manager::DrawBattlefield(std::vector<Card> c1_bf, std::vector<Card> c2_bf) {
  
  // Columns
  for (int i = 0; i < GRID_DIMENSIONS[0]; i++) {
    // Index to get cards from the battlefields
    int bf_index = 0; 
    // Offset based on the size of the card initials and card stats strings
    int special_row_offset = 0;

    // Selecting which battlefield to draw elements from
    std::vector<Card> bf_iterator;
    if (i == BF_PLAYER_ROW || i == BF_PLAYER_CARDS_STATS_ROW)
      bf_iterator = c1_bf;
    else
      bf_iterator = c2_bf;

    // Rows
    for (int j = 0; j < GRID_DIMENSIONS[1]; j++) {

      if (j == 0) {
        if (i + 1 >= 10) 
          std::cout << i + 1 << " |="; // Prints the left grid bar with 1 space
        else
          std::cout << i + 1 << "  |="; // Prints the left grid bar with 2 spaces
      }

      else if (j + 1 == GRID_DIMENSIONS[1]) std::cout << "=|"; // Prints the right grid bar

      // If the iteration is in a competitor's row
      else if (
        i == BF_PLAYER_ROW ||
        i == BF_PLAYER_CARDS_STATS_ROW ||
        i == BF_BOT_ROW ||
        i == BF_BOT_CARDS_STATS_ROW
      ) {

        // Offsetting the card spacing according to what it is being drawn
        int card_spacing = i == BF_PLAYER_ROW || i == BF_BOT_ROW ? 6 : 4;

        if (j % card_spacing == 0 && bf_iterator.size() > 0) {
          if (bf_index + 1 <= bf_iterator.size()) {
            
            // Crusader Priest == CP
            string card_initials = get_card_initials(bf_iterator[bf_index].card_name);
            int hp = bf_iterator[bf_index].hp;
            int atk = bf_iterator[bf_index].attack;

            // Updating the grid offset system between cards based on card names initials
            
            // Prints the card initials and its stats
            if (i == BF_PLAYER_CARDS_STATS_ROW || i == BF_BOT_CARDS_STATS_ROW) {
              std::string raw_stats = std::format("{0}/{1}", atk, hp);
              std::string card_stats = std::format("\033[1;36m{}\033[0m", raw_stats);
              if (special_row_offset != 0) special_row_offset += raw_stats.length() - 1;               
              else special_row_offset += raw_stats.length();
              std::cout << card_stats;

            } else if (i == BF_PLAYER_ROW || i == BF_BOT_ROW) {
              if (special_row_offset != 0) special_row_offset += card_initials.length() - 1;               
              else special_row_offset += card_initials.length();
              std::cout << std::format("\033[1;33m{}\033[0m", card_initials);
            }
            
            // Updates the count of cards in the battlefield
            bf_index++;
          } else {
            if (j < GRID_DIMENSIONS[1] - special_row_offset)
              std::cout << " ";
          }
          
        } else  {
          if (j < GRID_DIMENSIONS[1] - special_row_offset)
            std::cout << " ";
        }
        
      }
      
      else if (i == 0 || i + 1 == GRID_DIMENSIONS[0]) std::cout << "=";
      else std::cout << " ";
    }

    std::cout << endl;
  }
}

/// @brief Shows the `card_obj` properties such as hp, attack and modifiers.
/// @param card_obj Card object instance.
void Manager::InspectCard(Card card_obj) {
  // Creating the card name header based on the name length
  std::string header_art = "====";
  for (int i = 0; i < card_obj.card_name.length(); i++) 
    header_art += "=";
  
  // Drawing the card header name
  std::cout << "\n\033[1;33m" << header_art << std::endl 
        << "=\033[0;32m " << card_obj.card_name << " \033[1;33m=" << std::endl
        << header_art << "\033[0m"  
        << std::endl;

  // Card properties
  std::cout << "\033[1;31mAttack: \033[0m" << card_obj.attack << std::endl 
            << "\033[1;32mHealth: \033[0m" << card_obj.hp << std::endl
            << "\033[1;33mID: \033[0m" << card_obj.instance_id << std::endl
            << "\033[1;33mType: \033[0m" << card_obj.card_type << std::endl;
  
  if (!card_obj.modifiers.empty()) {
    // Card modifiers
    std::cout << "\n\033[1;35m=====================" << std::endl;
    std::cout << "=     \033[1;33mMODIFIERS\033[1;35m     =" << std::endl;
    std::cout << "=====================\033[0m\n" << std::endl;
  
    for (int i = 0; i < card_obj.modifiers.size(); i++) {
      Modifier &m = card_obj.modifiers[i];

      // Making sure the ids match
      if (card_obj.instance_id == m.id) {
        std::string type_color = m.modifier_type == "Debuff" ? "\033[1;31m" : "\033[1;32m";
        std::string atk_val_color = m.attack_val <= 0 ? "\033[1;31m" : "\033[1;32m";
        std::string hp_val_color = m.hp_val <= 0 ? "\033[1;31m" : "\033[1;32m";
        std::string val_signs = m.modifier_type == "Buff" ? "+" : "";
    
        std::cout << std::format("{0}. \033[1;33m{1}\033[0m | (A: {2}{3}{4}\033[0m, D: {5}{6}{7}\033[0m) | Type: {8}{9}\033[0m | Summoned on turn: \033[1;33m{10}\033[0m",
        i+1, m.modifier_name, atk_val_color, val_signs, m.attack_val, hp_val_color, 
        val_signs, m.hp_val, type_color, m.modifier_type, m.turn) << std::endl;
      }
    }
    
  }
}

/// @brief Finds the `card_obj`'s index inside `clash_queue`.
/// @param card_obj Card object instance.
/// @return The card index.
int Manager::FindCardIndex(Card card_obj) {
  int card_index = 0;

  for (int i = 0; i < clash_queue.size(); i++) {
    if (clash_queue[i].instance_id == card_obj.instance_id)
      card_index = i;
  }
  return card_index;
}

/// @brief Show players stats such as hp, hands, mana, etc...
/// @param cmp1 Player.
/// @param cmp2 Bot.
void Manager::DrawStatusBar(Competitor &cmp1, Competitor &cmp2) {
  cout << "\n\033[1;33m==================================================================================================================================\033[0m" << endl;
  cout 
      // Player stats display 
        << "\033[1;33m=\033[0m" << setw(20) << right << "\033[1;32mHP: \033[0m" << cmp1.health << " " 
        << "\033[1;32mHands: \033[0m" << cmp1.hands.size() << " "
        << "\033[1;32mMana: \033[0m" << cmp1.mana << " "
        << "\033[1;32mDeck: \033[0m" << cmp1.deck.get_total_cards() << " "
        << "\033[1;32mBattlefield: \033[0m" << cmp1.battlefield.size()

        // Turn display
        << "     \033[1;33m||\033[0m" 
        << format("\033[1;34m{}\033[0m", turn) 
        << "\033[1;33m||\033[0m     " 

        // Bot stats display
      << "\033[1;31mHP: \033[0m" << cmp2.health << " " 
        << "\033[1;31mHands: \033[0m" << cmp2.hands.size() << " "
        << "\033[1;31mMana: \033[0m" << cmp2.mana << " "
        << "\033[1;31mDeck: \033[0m" << cmp2.deck.get_total_cards() << " "
        << "\033[1;31mBattlefield: \033[0m" << cmp2.battlefield.size()

        << setw(20) << right << " \033[1;33m=\033[0m" << endl;
  cout << "\033[1;33m==================================================================================================================================\033[0m\n" << endl;
}

/// @brief Checks wether `cmp1` or `cmp2` lost, if so, will draw an ASCII art accordingly.
/// @param cmp1 Player.
/// @param cmp2 Bot.
/// @return Returns `1` for game over or `0` for game on.
int Manager::CheckWinner(Competitor &cmp1, Competitor &cmp2) {
  if (cmp1.health <= 0) {

    std::cout << "\n\033[1;35m======================================================" << std::endl;
    std::cout << "=                     \033[1;31mYOU LOOSE\033[1;35m                      =" << std::endl;
    std::cout << "======================================================\033[0m\n" << std::endl;


    std::cout << "\033[1;35m" << R"(
    
                                  ,--.
                                 {    }
                                 K,   }
                                /  ~Y`
                           ,   /   /
                          {_'-K.__/
                            `/-.__L._
                            /  ' /`\_}
                           /  ' /
                   ____   /  ' /
            ,-'~~~~    ~~/  ' /_
          ,'             ``~~~  ',
        (                        Y
       {                         I
      {      -                    `,
      |       ',                   )
      |        |   ,..__      __. Y
      |    .,_./  Y ' / ^Y   J   )|
      \           |' /   |   |   ||
       \          L_/    . _ (_,.'(
        \,   ,      ^^""' / |      )
          \_  \          /,L]     /
            '-_~-,       ` `   ./`
                `'{_            )
                    ^^\..___,.--`

    )" << "\033[0m" << std::endl;


    std::cout << "\n\033[1;32mNote: To play again, run the program from the terminal again\033[0m\n" << std::endl;

    return 1;
  } else if (cmp2.health <= 0) {
        
    std::cout << "\n\033[1;33m======================================================" << std::endl;
    std::cout << "=                      \033[1;32mYOU WIN\033[1;33m                       =" << std::endl;
    std::cout << "======================================================\033[0m\n" << std::endl;


    std::cout << "\033[1;33m" << R"(

         %%=         -@           +#-         
    ### .%%#        -@@@         -+@#     @##.
    ### %%@##      .@@@@@        *+-##  *%%@##
    ###.%%%+##    .-@@@@@@ :=   **+-:## ===###
    ###@%%++=##   -#@@@@@@#=@@ =**+-:##+==@###
    ####@-++*##= +##@@@@@@=@@@@=**+-:.#===####
    +###%-++**##*=##@@@@@*@@@@@@**+-:.===#####
    :###:-++***#####@@@@*@@@@@@@@*+-:.**@#####
    -##.:-++***=####@@@@@@@@@@@@@#+-:***######
    --#.:-++***==###@@@%@@@@@@@@@##-+**######@
    -:@.:-++***==%##@@%%@@@@@@@@@###**@######@
    :...-+++**===@#@%%%@@@@@@@@@###=*#######.
    :...--++**===%#%%%%@@@@@@@@@############.
    :...:-++**===%%%%%%@@@@@@@@@###########@.
    ::..:-++**===%%%%%%@@@@@@@@@###########@ 
    ::..:-++**===%%%%%%@@@@@@@@@###########@ 
    ::..:-++**===%%%%%%@@@@@@@@@###########@ 
      ..:-++**===%%%%%%@@@@@@@@@##########   
          ++**===%%%%%%@@@@@@@@@######:      
                    %%%%@@@@@@                

    )" << "\033[0m" << std::endl;

    std::cout << "\n\033[1;32mNote: To play again, run the program from the terminal again\033[0m\n" << std::endl;

    return 1;
  } else {
    return 0;
  }
}