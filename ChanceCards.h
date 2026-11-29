#ifndef CHANCECARDS_H
#define CHANCECARDS_H

#include "Card.h"
#include <string>

using namespace std;

class ChanceCards
{
    private:
        Card cards[16];
        int nextCardIndex;
    public:
        ChanceCards();

        void shuffleCards();
        Card getCard(int index);
        Card getNextCard();
        Card drawCard();
};

#endif