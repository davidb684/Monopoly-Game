#ifndef PLAYER_H
#define PLAYER_H

#include "Properties.h"
#include "Property.h"
#include <string>
#include <vector>

using namespace std;

class Player
{
    private:
        string name;
        int money;
        int position;
        int turn;
        vector<int> properties;
        vector<int> mortgagedProperties;
        int utilitiesOwned;
        bool isInJail;
        int jailTurns;
        int getOutOfJailCards;
        bool isBankrupt;
    public:
        Player(string playername);

        string getName();
        int getMoney();
        int getPosition();
        int getTurn();
        vector<int> getProperties();
        vector<int> getMortgagedProperties();
        int getJailCards();
        int getUtilitiesOwned();
        bool getIsInJail();
        int getJailTurns();
        bool getIsBankrupt();

        void setTurn(int t);
        void changePosition(int num);
        void setPosition(int num);
        void addMoney(int amount);
        void addProperty(int position);
        void addMortgagedProperty(int position);
        void removeProperty(int position);
        void removeMortgagedProperty(int position);
        void addJailCards(int num);
        void addUtilitiesOwned(int num);
        void setJailStatus(bool jailed);
        void addJailTurns(int num);
        void setJailTurns(int num);
        void setIsBankrupt(bool bankrupt);
};

#endif