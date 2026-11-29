#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"
#include "Properties.h"
#include "ChanceCards.h"
#include "CommunityChest.h"
#include "Bank.h"

#include <vector>

using namespace std;

class Game
{
    private:
        Board gameb;
        vector<Player> players;
        Properties gamep;
        ChanceCards gamech;
        CommunityChest gameco;
        Bank gameBank;
        int playerTurn;
        int diceRoll;
        bool hasRolledDouble;
        int pot;
        bool hasPassedGo;
        bool hasEnded;
    public:
        Game();
        Game(vector<Player> players);

        void startGame();

        void playerChoice(Player& player);
        void playerChoiceJailed(Player& player);
        void rollDice(Player& player, bool isSpace);
        void landedOnSpace(Player& player);
        void buyHouse(Player& player);
        void sellHouse(Player& player);
        void mortgage(Player& player);
        void unmortgage(Player& player);
        void viewProperties(Player& player);
        void landedOnProperty(Player& player, Property& prop, int rentMultiplier);
        void propertyDecision(Player& player, Property& prop);
        void poorOptions(Player& player, int price, bool canDecline, Player* creditor = nullptr);

        bool canMortgage(Player& player);
        bool canSellHouse(Player& player);

        void declareBankruptcy(Player& player);
        void declareBankruptcy(Player& player, Player& playerOwed);

        void giveBrown(Player& player);
};

#endif