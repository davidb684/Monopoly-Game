#include "Bank.h"

Bank::Bank()
{
    for (int i = 0; i < 32; i++)
    {
        houses[i] = House();
    }
    for (int i = 0; i < 12; i++)
    {
        hotels[i] = House();
    }
}

//getters
int Bank::getHouses()
{
    int num = 0;
    for (House house : houses)
    {
        if (house.isBought == false)
        {
            num++;
        }
    }
    return num;
}
int Bank::getHotels()
{
    int num = 0;
    for (House hotel : hotels)
    {
        if (hotel.isBought == false)
        {
            num++;
        }
    }
    return num;
}

//setters
void Bank::takeHouse(Player& player, Properties& props, string colorGroup, int propertyPosition)
{
    for (House& house : houses)
    {
        if (house.isBought == false)
        {
            house.isBought = true;
            house.colorGroup = colorGroup;
            house.owner = player.getTurn();
            house.propertyPosition = propertyPosition;
            house.order = props.getPropertyByPos(propertyPosition).getHouses() + 1;
            break;
        }
    }
}
void Bank::takeHotel(Player& player, Properties& props, string colorGroup, int propertyPosition)
{
    for (House& hotel : hotels)
    {
        if (hotel.isBought == false)
        {
            hotel.isBought = true;
            hotel.colorGroup = colorGroup;
            hotel.owner = player.getTurn();
            hotel.propertyPosition = propertyPosition;
            hotel.order = 5;
            break;
        }
    }
}
void Bank::addHouse(Player& player, Properties& props, string colorGroup, int propertyPosition)
{
    int highestOrder = 0;
    int selectedIndex = -1;

    for (int i = 0; i < 32; i++)
    {
        if (houses[i].isBought &&
            houses[i].owner == player.getTurn() &&
            houses[i].propertyPosition == propertyPosition &&
            houses[i].order > highestOrder)
        {
            highestOrder = houses[i].order;
            selectedIndex = i;
        }
    }

    if (selectedIndex != -1)
    {
        houses[selectedIndex] = House();
    }
}
void Bank::addHotel(Player& player, Properties& props, string colorGroup, int propertyPosition)
{
    for (House& hotel : hotels)
    {
        if (hotel.isBought && 
            hotel.owner == player.getTurn() &&
            hotel.propertyPosition == propertyPosition)
        {
            hotel = House();
            break;
        }
    }
}

void Bank::returnHouses(Player& player, string colorGroup, int propertyPosition)
{
    for (House& house : houses)
    {
        if (house.isBought &&
            house.owner == player.getTurn() &&
            house.propertyPosition == propertyPosition)
        {
            house = House();
        }
    }
}