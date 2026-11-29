#include "ChanceCards.h"
#include <algorithm>
#include <random>

ChanceCards::ChanceCards()
{
    /*
    string description;
    string cardType;
    int moneyAmount;
    int destination;
    bool outOfJail;
    */
    
    /*
    Types:
    -COLLECT_MONEY
    -PAY_MONEY
    -MOVE
    -MOVE_COLLECT_GO
    -MOVE_WITH_GO_BONUS
    -MOVE_BACK
    -GO_TO_JAIL
    -GET_OUT_OF_JAIL_FREE
    -PAY_EACH_PLAYER
    -COLLECT_FROM_EACH_PLAYER
    -REPAIRS
    -NEAREST_RAILROAD
    -NEAREST_UTILITY
    */
    nextCardIndex = 0;
    
    cards[0] = Card(
        "Advance to Boardwalk",
        "Move directly to Boardwalk (position 40). If it's unowned, you can buy it. If owned, pay rent.",
        "MOVE",
        0, 39, false
    );
    cards[1] = Card(
        "Advance to GO",
        "Move directly to GO (position 1) and collect $200.",
        "MOVE_COLLECT_GO",
        200, 0, false
    );
    cards[2] = Card(
        "Advance to Illinois Avenue",
        "Move to Illinois Avenue (position 25). Collect $200 if you pass GO. Resolve the property normally.",
        "MOVE_WITH_GO_BONUS",
        0, 24, false
    );
    cards[3] = Card(
        "Advance to St. Charles Place",
        "Move to St. Charles Place (position 12). Collect $200 if you pass GO. Resolve the property normally.",
        "MOVE_WITH_GO_BONUS",
        0, 11, false
    );
    cards[4] = Card(
        "Advance to nearest Railroad",
        "Move to the next Railroad in the direction of movement. If unowned, you may purchase it. If owned, pay twice its normal rent.",
        "NEAREST_RAILROAD",
        0, -1, false
    );
    cards[5] = Card(
        "Advance to nearest Railroad",
        "Move to the next Railroad in the direction of movement. If unowned, you may purchase it. If owned, pay twice its normal rent.",
        "NEAREST_RAILROAD",
        0, -1, false
    );
    cards[6] = Card(
        "Advance to nearest Utility",
        "Move to the next Utility. If unowned, you may purchase it. If owned, roll the dice and pay the owner 10 times the dice total.",
        "NEAREST_UTILITY",
        0, -1, false
    );
    cards[7] = Card(
        "Bank Dividend",
        "Collect $50 from the Bank",
        "COLLECT_MONEY",
        50, -1, false
    );
    cards[8] = Card(
        "Get Out of Jail Free",
        "Keep this card until you need it. It allows you to leave Jail without paying the $50 fee.",
        "GET_OUT_OF_JAIL_FREE",
        0, -1, true
    );
    cards[9] = Card(
        "Move back three spaces",
        "Move backward exactly three spaces. Resolve whatever space you land on, including drawing another card if applicable.",
        "MOVE_BACK",
        0, -1, false
    );
    cards[10] = Card(
        "Go directly to Jail",
        "Move direclty to Jail (position 11). Do not collect $200 for passing GO. Your turn ends.",
        "GO_TO_JAIL",
        0, 10, false
    );
    cards[11] = Card(
        "General Repairs",
        "Pay the Bank $25 for every house and $100 for every hotel you own.",
        "REPAIRS",
        0, -1, false
    );
    cards[12] = Card(
        "Chairman of the Board",
        "Pay $50 to every other player",
        "PAY_EACH_PLAYER",
        -50, -1, false
    );
    cards[13] = Card(
        "Speeding Fine",
        "Pay the Bank $15",
        "PAY_MONEY",
        -15, -1, false
    );
    cards[14] = Card(
        "Building Loan Matures",
        "Collect $150 from the Bank",
        "COLLECT_MONEY",
        150, -1, false
    );
    cards[15] = Card(
        "Advance to Reading Railroad",
        "Move to Reading Railroad (position 6). Collect $200 if you pass GO. Resolve the Railroad normally.",
        "MOVE_WITH_GO_BONUS",
        0, 5, false
    );

    shuffleCards();
}

void ChanceCards::shuffleCards()
{
    int size = sizeof(cards) / sizeof(cards[0]);
    random_device rd;
    mt19937 g(rd());

    shuffle(cards, cards + size, g);
}

Card ChanceCards::getCard(int i)
{
    return cards[i];
}

Card ChanceCards::getNextCard()
{
    return cards[nextCardIndex];
}

Card ChanceCards::drawCard()
{
    Card card = getNextCard();

    nextCardIndex++;

    if (nextCardIndex == 16)
    {
        nextCardIndex = 0;
    }

    return card;
}