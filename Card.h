#ifndef CARD_H
#define CARD_H

#include <string>

using namespace std;

class Card
{
    private:
        string name;
        string description;
        string cardType;
        int moneyAmount;
        int destination;
        bool outOfJail;
    public:
        Card();    
        Card(
            string name,
            string description, 
            string cardType,
            int moneyAmount,
            int destination,
            bool outOfJail
        );
        
        string getName();
        string getDescription();
        string getCardType();
        int getMoneyAmount();
        int getDestination();
        bool getIsOutOfJail();

        void printCard();
};

#endif