#include "CommunityChest.h"
#include <algorithm>
#include <random>

using namespace std;

CommunityChest::CommunityChest()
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

    cards[0] = Card(
        "Help an elderly neighbor",
        "Collect $100 from the Bank.",
        "COLLECT_MONEY",
        100, -1, false
    );
    cards[1] = Card(
        "Organize a commuinty cleanup",
        "Collect $50 from the Bank.",
        "COLLECT_MONEY",
        50, -1, false
    );
    cards[2] = Card(
        "Volunteer for blood donation",
        "Collect $10 from the Bank.",
        "COLLECT_MONEY",
        10, -1, false
    );
    cards[3] = Card(
        "Buy from a school bake sale",
        "Pay $50 to the Bank.",
        "PAY_MONEY",
        -50, -1, false
    );
    cards[4] = Card(
        "Get out of jail free",
        "Receive a Get Out of Jail Free Card. Keep it until you use it.",
        "GET_OUT_OF_JAIL_FREE",
        0, -1, true
    );
    cards[5] = Card(
        "Organize a neighborhood party",
        "Collect $10 from each player.",
        "COLLECT_FROM_EACH_PLAYER",
        10, -1, false
    );
    cards[6] = Card(
        "Loud music disturbs the neighbors",
        "Go directly to Jail. Do not pass GO or collect $200. Your turn ends.",
        "GO_TO_JAIL",
        0, 10, false
    );
    cards[7] = Card(
        "Help a neighbor with groceries",
        "Collect $20 from the Bank.",
        "COLLECT_MONEY",
        20, -1, false
    );
    cards[8] = Card(
        "Help build a playground",
        "Collect $100 from the Bank.",
        "COLLECT_MONEY",
        100, -1, false
    );
    cards[9] = Card(
        "Help children at a hospital",
        "Collect $100 from the Bank.",
        "COLLECT_MONEY",
        100, -1, false
    );
    cards[10] = Card(
        "Attend a school fundraiser",
        "Pay $100 to the Bank.",
        "PAY_MONEY",
        -100, -1, false
    );
    cards[11] = Card(
        "Finish a fundraising race",
        "Advance to GO. Collect $200.",
        "MOVE_COLLECT_GO",
        200, 0, false
    );
    cards[12] = Card(
        "Help neighbors after a storm",
        "Collect $200 from the Bank.",
        "COLLECT_MONEY",
        200, -1, false
    );
    cards[13] = Card(
        "Donate to an animal shelter",
        "Pay $50 to the Bank.",
        "PAY_MONEY",
        -50, -1, false
    );
    cards[14] = Card(
        "Pay building repair costs",
        "Pay $40 for each house and $115 for each hotel.",
        "REPAIRS",
        0, -1, false
    );
    cards[15] = Card(
        "Organize a school bake sale",
        "Collect $25 from the Bank.",
        "COLLECT_MONEY",
        25, -1, false
    );

    shuffleCards();
}

void CommunityChest::shuffleCards()
{
    int size = sizeof(cards) / sizeof(cards[0]);
    random_device rd;
    mt19937 g(rd());

    shuffle(cards, cards + size, g);
}

Card CommunityChest::getCard(int i)
{
    return cards[i];
}

Card CommunityChest::getNextCard()
{
    return cards[nextCardIndex];
}

Card CommunityChest::drawCard()
{
    Card card = getNextCard();

    nextCardIndex++;

    if (nextCardIndex == 16)
    {
        nextCardIndex = 0;
    }

    return card;
}