#ifndef BANK_H
#define BANK_H

#include "Properties.h"
#include "Player.h"

#include <string>

using namespace std;

struct House
{
    string colorGroup = "";
    int owner = -1;
    int order = -1;
    int propertyPosition = -1;
    bool isBought = false;
};

class Bank
{
    private:
        House houses[32];
        House hotels[12];
    public:
        Bank();

        int getHouses();
        int getHotels();

        void takeHouse(Player& player, Properties& props, string colorGroup, int propertyPosition);
        void takeHotel(Player& player, Properties& props, string colorGroup, int propertyPosition);

        void addHouse(Player& player, Properties& props, string colorGroup, int propertyPosition);
        void addHotel(Player& player, Properties& props, string colorGroup, int propertyPosition);

        void returnHouses(Player& player, string colorGroup, int propertyPosition);
};

#endif