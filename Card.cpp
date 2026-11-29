#include "Card.h"

#include <iostream>

using namespace std;

Card::Card()
{
    name = "";
    description = "";
    cardType = "";
    moneyAmount = 0;
    int destination = -1;
    bool outOfJail = false;
}

Card::Card(
    string cName,
    string cDescription, 
    string cCardType, 
    int cMoneyAmount, 
    int cDestination, 
    bool cOutOfJail
)
{
    name = cName;
    description = cDescription;
    cardType = cCardType;
    moneyAmount = cMoneyAmount;
    destination = cDestination;
    outOfJail = cOutOfJail;
}

string Card::getName()
{
    return name;
}

string Card::getDescription()
{
    return description;
}

string Card::getCardType()
{
    return cardType;
}

int Card::getMoneyAmount()
{
    return moneyAmount;
}

int Card::getDestination()
{
    return destination;
}

bool Card::getIsOutOfJail()
{
    return outOfJail;
}

void Card::printCard()
{
    cout << "\n\t" << name << endl;
    cout << "\n\t" << description << "\n\n";
}