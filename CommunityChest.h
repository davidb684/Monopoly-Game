#ifndef COMMUNITYCHEST_H
#define COMMUNITYCHEST_H

#include "Card.h"
#include <string>

using namespace std;

class CommunityChest
{
    private:
        Card cards[16];
        int nextCardIndex;
    public:
        CommunityChest();

        void shuffleCards();
        Card getCard(int index);
        Card getNextCard();
        Card drawCard();
};

#endif