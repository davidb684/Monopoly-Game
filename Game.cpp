#include "Game.h"
#include "Pause.h"

#include <iostream>
#include <random>
#include <vector>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <stdexcept>

using namespace std;

Pause p = Pause();

Game::Game()
{
    gameb = Board();
    players = vector<Player>(8, Player(""));
    gamep = Properties();
    gamech = ChanceCards();
    gameco = CommunityChest();
    gameBank = Bank();

    playerTurn = 0;
    diceRoll = 0;
    hasRolledDouble = false;
    pot = 0;
    hasPassedGo = false;
    hasEnded = false;
};

Game::Game(vector<Player> gPlayers)
{
    gameb = Board();
    players = gPlayers;
    gamep = Properties();
    gamech = ChanceCards();
    gameco = CommunityChest();
    gameBank = Bank();

    playerTurn = 0;
    diceRoll = 0;
    hasRolledDouble = false;
    pot = 0;
    hasPassedGo = false;
    hasEnded = false;
}

void Game::startGame()
{   
    //loading message
    cout << "\nStarting game";
    p.dots();
    cout << "\nDealing money";
    p.dots();
    cout << "\nShuffling cards";
    p.dots();
    cout << "\n\nGame started!\n" << endl;
    p.pauseSecs(1);

    //game logic
    while (!hasEnded)
    {
        //initializing
        Player* currPlayer = &players[playerTurn];
        string currName = currPlayer->getName();
        int currPosition = currPlayer->getPosition();
        Space currSpace = gameb.getSpace(currPosition);

        //player turn
        cout << currName << "'s turn" << endl;
        cout << "Money: $" << currPlayer->getMoney() << endl;
        cout << "Position: " << currSpace.getName() << " (" << currPosition + 1 << ")" << endl;
        p.pauseSecs(1);
        (currPlayer->getIsInJail() ? playerChoiceJailed(*currPlayer) : playerChoice(*currPlayer));
        p.pauseSecs(1);

        int activePlayers = 0;
        for (Player& player : players)
        {
            if (!player.getIsBankrupt())
            {
                activePlayers++;
            }
        }
        if (activePlayers <= 1)
        {
            hasEnded = true;
            for (Player& player : players)
            {
                if (!player.getIsBankrupt())
                {
                    cout << player.getName() << " wins!" << endl;
                    break;
                }
            }
        }

        if (!hasRolledDouble)
        {
            do
            {
                playerTurn = (playerTurn + 1) % size(players);
            }
            while (players[playerTurn].getIsBankrupt());
        }
    }
}

void Game::playerChoice(Player& player)
{
    char choice = '0';
    while (choice != '1')
    {
        bool validChoice = false;
        while (!validChoice)
        {
            try
            {
                cout << "\n\t1. Roll the dice" << endl;
                cout << "\t2. Buy houses or hotels" << endl;
                cout << "\t3. Sell houses or hotels" << endl;
                cout << "\t4. Mortgage a property" << endl;
                cout << "\t5. Unmortgage a property" << endl;
                cout << "\t6. View properties" << endl;
                cout << "\nWhat would you like to do?: ";

                cin >> choice;

                if (choice < '1' || choice > '6')
                {
                    throw invalid_argument("Please enter a valid option.");
                }

                validChoice = true;
            }
            catch (const invalid_argument& e)
            {
                cout << e.what() << endl;
            }
        }

        switch (choice)
        {
            case '1':
                rollDice(player, true);
                break;
            case '2':
                buyHouse(player);
                break;
            case '3':
                sellHouse(player);
                break;
            case '4':
                mortgage(player);
                break;
            case '5':
                unmortgage(player);
                break;
            case '6':
                viewProperties(player);
                break;
            /*
            case '7':
                giveBrown(player);
                break;
            */
            
        }
    }
}

void Game::playerChoiceJailed(Player& player)
{
    char choice = '0';
    bool escape = false;
    while (!escape)
    {
        int attempts = 0;
        do
        {
            if (attempts > 0)
            {
                cout << "\nPlease enter a valid option.";
            }
            if (player.getJailTurns() < 3)
            {
                cout << "\n\t1. Roll the dice" << endl;
            }
            cout << "\t2. Pay $50" << (player.getMoney() - 50 >= 0 ? " (You would have $" + to_string(player.getMoney() - 50) + " remaining)" : " (You do not have enough money)") << endl;
            cout << "\t3. Buy houses or hotels" << endl;
            cout << "\t4. Sell houses or hotels" << endl;
            cout << "\t5. Mortgage a property" << endl;
            cout << "\t6. Unmortgage a property" << endl;
            cout << "\t7. View properties" << endl;
            if (player.getJailCards() > 0) {cout << "\t8. Use Get Out of Jail Free card" << endl;}
            cout << "\nWhat would you like to do?: ";
            cin >> choice;

            attempts++;
        } while (choice < (player.getJailTurns() < 3 ? '1' : '2') || choice > (player.getJailCards() > 0 ? '8' : '7'));

        switch (choice)
        {
            case '1':
                rollDice(player, false);
                player.addJailTurns(1);
                if (hasRolledDouble)
                {
                    player.setJailStatus(false);
                    player.setJailTurns(0);
                    cout << "\nYou rolled a double! You are out of jail." << endl;
                    p.pauseMilli(500);
                    hasPassedGo = false;
                    int newPos = player.getPosition() + diceRoll;
                    if (newPos > 39)
                    {
                        hasPassedGo = true;
                        player.setPosition(newPos - 40);

                        cout << "\nPassed GO; granted $200!" << endl;
                        player.addMoney(200);
                        cout << "\tMoney: $" << player.getMoney() << endl;
                    }
                    else
                    {
                        player.setPosition(newPos);
                    }

                    landedOnSpace(player);
                    hasRolledDouble = false;
                }
                else
                {
                    cout << "\nYou did not roll a double. You have " << 3 - player.getJailTurns() << " turns remaining to roll a double." << endl;
                }
                escape = true;
                break;
            case '2':
                if (player.getMoney() - 50 >= 0)
                {
                    player.addMoney(-50);
                    player.setJailStatus(false);
                    player.setJailTurns(0);
                    cout << "\nYou paid $50 and are out of jail." << endl;
                    rollDice(player, true);
                    escape = true;
                }
                else
                {
                    cout << "\nYou do not have enough money to pay the $50 fine." << endl;
                    poorOptions(player, 50, (player.getJailTurns() >= 3 && player.getJailCards() == 0 ? false : true));
                }
                break;
            case '3':
                buyHouse(player);
                break;
            case '4':
                sellHouse(player);
                break;
            case '5':
                mortgage(player);
                break;
            case '6':
                unmortgage(player);
                break;
            case '7':
                viewProperties(player);
                break;
            case '8':
                player.addJailCards(-1);
                player.setJailStatus(false);
                player.setJailTurns(0);
                cout << "\nYou used a Get Out of Jail Free card. You're now out of Jail!" << endl;
                rollDice(player, true);
                escape = true;
                break;
        }
    }
}

void Game::rollDice(Player& player, bool isSpace)
{   
    hasRolledDouble = false;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> distrib (1, 6);

    int dice1 = distrib(gen);
    int dice2 = distrib(gen);

    if (dice1 == dice2)
    {
        hasRolledDouble = true;
    }

    diceRoll = dice1 + dice2;

    cout << "\n\tRolling dice";
    p.dots();

    string currName = player.getName();
    int currPosition = player.getPosition();

    cout << "\n\t" << currName << " rolled: " << dice1 << " & " << dice2 << " (" << diceRoll << ")" << "\n";

    if (isSpace)
    {
        //player position
        p.pauseMilli(500);
        hasPassedGo = false;
        int newPos = currPosition + diceRoll;
        if (newPos > 39)
        {
            hasPassedGo = true;
            player.setPosition(newPos - 40);
            currPosition = player.getPosition();

            cout << "\nPassed GO; granted $200!" << endl;
            player.addMoney(200);
            cout << "\tMoney: $" << player.getMoney() << endl;
        }
        else
        {
            player.setPosition(newPos);
            currPosition = player.getPosition();
        }

        landedOnSpace(player);
    }
}

void Game::landedOnSpace(Player& player)
{
    int currPosition = player.getPosition();
    Space currSpace = gameb.getSpace(currPosition);
    string currSpaceType = currSpace.getType();
    p.pauseSecs(1);
    cout << "\n\tYou landed on " << currSpace.getName() << "! (position " << currPosition + 1 << ")\n\n";
    if (currSpaceType == "PROPERTY" || currSpaceType == "RAILROAD" || currSpaceType == "UTILITY")
    {
        Property& currProp = gamep.getPropertyByPos(currPosition);
        landedOnProperty(player, currProp, 1);
    }
    else if (currSpaceType == "CHANCE" || currSpaceType == "COMMUNITY_CHEST")
    {
        Card card = (currSpaceType == "CHANCE" ? gamech.drawCard() : gameco.drawCard());
        cout << "\n" << (currSpaceType == "CHANCE" ? "CHANCE:" : "COMMUNITY CHEST:") << endl;
        card.printCard();

        string type = card.getCardType();
        int dest = card.getDestination();
        if (type == "MOVE")
        {
            player.setPosition(dest);
            landedOnSpace(player);
        }
        else if (type == "MOVE_COLLECT_GO")
        {
            player.setPosition(dest);
            player.addMoney(card.getMoneyAmount());
            cout << "\nMoved to GO and added $200. You now have $" << player.getMoney() << "\n\n";
        }
        else if (type == "MOVE_WITH_GO_BONUS")
        {
            if (player.getPosition() > dest)
            {
                player.addMoney(200);
                cout << "\nPassed GO! Added $200. You now have $" << player.getMoney() << endl;
            }
            player.setPosition(dest);
            landedOnSpace(player);
        }
        else if (type == "NEAREST_RAILROAD")
        {
            int pos = player.getPosition();
            Space sp = gameb.getSpace(pos);
            while (sp.getType() != "RAILROAD")
            {
                pos = (pos + 1) % 40;
                sp = gameb.getSpace(pos);
            }
            player.setPosition(pos);
            Property& currProp = gamep.getPropertyByPos(player.getPosition());
            landedOnProperty(player, currProp, 2);
        }
        else if (type == "UTILITY")
        {
            int pos = player.getPosition();
            Space sp = gameb.getSpace(pos);
            while (sp.getType() != "UTILITY")
            {
                pos = (pos + 1) % 40;
                sp = gameb.getSpace(pos);
            }
            player.setPosition(pos);
            Property& currProp = gamep.getPropertyByPos(player.getPosition());
            rollDice(player, false);
            landedOnProperty(player, currProp, 0);
        }
        else if (type == "COLLECT_MONEY")
        {
            player.addMoney(card.getMoneyAmount());
            cout << "\nCollected $" << card.getMoneyAmount() << ". You now have $" << player.getMoney() << "\n\n";
        }
        else if (type == "GET_OUT_OF_JAIL_FREE")
        {
            player.addJailCards(1);
            cout << "\nYou now have " << player.getJailCards() << " Get Out of Jail Free cards. If you're sent to jail, you can use it on your next turn.\n\n";
        }
        else if (type == "MOVE_BACK")
        {
            player.changePosition(-3);
            landedOnSpace(player);
        }
        else if (type == "GO_TO_JAIL")
        {
            player.setPosition(dest);
            player.setJailStatus(true);
            hasRolledDouble = false;
            cout << "\nYou have been sent to jail. To be released, you must either roll a double, pay $50 to the bank, or use a Get Out of Jail Free card on your next turn.\n\n";
        }
        else if (type == "REPAIRS")
        {
            vector<int> props = player.getProperties();
            int repairCost = 0;

            for (int i = 0; i < size(props); i++)
            {
                Property& prop = gamep.getPropertyByPos(props[i]);

                if (prop.getPropertyType() != "COLOR_PROPERTY")
                {
                    continue;
                }

                if (currSpaceType == "CHANCE")
                {
                    if (prop.getHasHotel())
                    {
                        repairCost += 100;
                    }
                    else
                    {
                        repairCost += prop.getHouses() * 25;
                    }
                }
                else if (currSpaceType == "COMMUNITY_CHEST")
                {
                    if (prop.getHasHotel())
                    {
                        repairCost += 115;
                    }
                    else
                    {
                        repairCost += prop.getHouses() * 40;
                    }
                }
            }

            if (player.getMoney() < repairCost)
            {
                cout << "\nYou do not have enough money to pay for repairs." << endl;
                poorOptions(player, repairCost, false);
            }

            if (player.getIsBankrupt())
            {
                return;
            }

            if (player.getMoney() < repairCost)
            {
                cout << "\nYou still cannot afford the repairs." << endl;
                return;
            }

            player.addMoney(-repairCost);

            cout << "\nYou paid $" << repairCost << " in repairs. You now have $" << player.getMoney() << "\n\n";
        }
        else if (type == "PAY_EACH_PLAYER")
        {
            int payment = abs(card.getMoneyAmount());
            int totalDebt = 0;
            for (int i = 0; i < size(players); i++)
            {
                if (players[i].getTurn() != player.getTurn() && !players[i].getIsBankrupt())
                {
                    totalDebt += payment;
                }
            }

            if (player.getMoney() < totalDebt)
            {
                cout << "\nYou do not have enough money to pay each player. " << endl;
                poorOptions(player, totalDebt, false);
            }

            if (player.getIsBankrupt())
            {
                return;
            }

            if (player.getMoney() < totalDebt)
            {
                cout << "\nYou still cannot afford the payment" << endl;
                return;
            }
            
            string choice = "";
            cout << "\nYou must pay $" << totalDebt << " total. You will be left with $" << player.getMoney() - totalDebt << ". Proceed? (press any character): ";
            cin >> choice;

            for (int i = 0; i < size(players); i++)
            {
                if (players[i].getTurn() != player.getTurn() && !players[i].getIsBankrupt())
                {
                    players[i].addMoney(-payment);
                    cout << players[i].getName() << " earned $" << payment << " and now has $" << players[i].getMoney() << endl;
                }
            }
            player.addMoney(-totalDebt);
            cout << "\nYou paid $" << payment << " to each player. You now have $" << player.getMoney() << "\n\n";
        }
        else if (type =="COLLECT_FROM_EACH_PLAYER")
        {
            int payment = card.getMoneyAmount();
            int totalSurplus = 0;
            for (int i = 0; i < size(players); i++)
            {
                if (players[i].getTurn() != player.getTurn() && !players[i].getIsBankrupt())
                {
                    players[i].addMoney(-payment);
                    totalSurplus += payment;
                    cout << players[i].getName() << " paid $" << payment << " and now has $" << players[i].getMoney() << endl;
                }
            }
            player.addMoney(totalSurplus);
            cout << "\nYou collected $" << payment << " from each player. You now have $" << player.getMoney() << "\n\n";
        }
        else if (type == "PAY_MONEY")
        {
            int payment = card.getMoneyAmount();
            if (player.getMoney() < abs(payment))
            {
                cout << "\nYou do not have enough money to pay the bank. " << endl;
                poorOptions(player, abs(payment), false);
            }

            if (player.getIsBankrupt())
            {
                return;
            }

            if (player.getMoney() < abs(payment))
            {
                cout << "\nYou still cannot afford the payment" << endl;
                return;
            }

            string choice = "";
            cout << "\nYou must pay $" << abs(payment) << " to the bank. You will be left with $" << player.getMoney() - abs(payment) << ". Proceed? (press any character): ";
            cin >> choice;
            player.addMoney(payment);
            pot += abs(payment);
            cout << "\nYou paid $" << abs(payment) << " to the bank. You now have $" << player.getMoney() << "\n\n";
        }
    }
    else if (currSpaceType == "TAX")
    {
            int payment = (player.getPosition() == 4 ? 200 : 100);
            if (player.getMoney() < payment)
            {
                cout << "\nYou do not have enough money to pay the bank. " << endl;
                poorOptions(player, payment, false);
            }

            if (player.getIsBankrupt())
            {
                return;
            }

            if (player.getMoney() < abs(payment))
            {
                cout << "\nYou still cannot afford the payment" << endl;
                return;
            }

            string choice = "";
            cout << "\nYou must pay $" << payment << " to the bank. You will be left with $" << player.getMoney() - payment << ". Proceed? (press any character): ";
            cin >> choice;
            player.addMoney(-payment);
            pot += payment;
            cout << "\nYou paid $" << payment << " to the bank. You now have $" << player.getMoney() << "\n\n";
    }
    else if (currSpaceType == "GO_TO_JAIL")
    {
        player.setPosition(10);
        player.setJailStatus(true);
        hasRolledDouble = false;
        cout << "\nYou have been sent to jail. To be released, you must either roll a double, pay $50 to the bank, or use a Get Out of Jail Free card on your next turn.\n\n";
    }
    else if (currSpaceType == "FREE_PARKING")
    {
        if (pot > 0)
        {
            player.addMoney(pot);
            cout << "\nYou collected $" << pot << " from the Free Parking pot. You now have $" << player.getMoney() << "\n\n";
            pot = 0;
        }
        else
        {
            cout << "\nNo money in the pot.\n\n";
        }
    }
}

void Game::buyHouse(Player& player)
{
    vector<int> playerProps = player.getProperties();

    if (size(playerProps) == 0)
    {
        cout << "\nYou don't own any properties." << endl;
        return;
    }

    //determines whether the player owns a color group
    vector<string> colorGroupsOwned;
    vector<string> colorsSearched;
    for (int pos : playerProps)
    {
        Property& currProp = gamep.getPropertyByPos(pos);

        if (currProp.getPropertyType() != "COLOR_PROPERTY")
        {
            continue;
        }

        
        string color = currProp.getColorGroup();
        bool alreadySearched = false;
        for (string s : colorsSearched)
        {
            if (s == color)
            {
                alreadySearched = true;
                break;
            }
        }

        if (alreadySearched)
        {
            continue;
        }
        colorsSearched.push_back(color);

        bool ownsGroup = true;
        bool hasMortgage = false;
        for (int i = 0; i < 28; i++)
        {
            Property& groupProp = gamep.getPropertyByIndex(i);

            if (groupProp.getColorGroup() == color)
            {
                if (groupProp.getOwnerNumber() != player.getTurn())
                {
                    ownsGroup = false;
                    break;
                }

                if (groupProp.getIsMortgaged())
                {
                    hasMortgage = true;
                }
            }
        }

        if (ownsGroup && !hasMortgage)
        {
            colorGroupsOwned.push_back(color);
        }
    }

    if (size(colorGroupsOwned) == 0)
    {
        cout << "\nYou don't own a complete color group. You cannot buy houses." << endl;
        return;
    }

    vector<int> validProps;
    cout << "\nYour properties eligible to purchase a house:\n" << endl;
    int counter = 1;
    for (string color: colorGroupsOwned)
    {
        int lowestHouses = 5;

        for (int i = 0; i < 28; i++)
        {
            Property& groupProp = gamep.getPropertyByIndex(i);

            if (groupProp.getColorGroup() == color && groupProp.getHouses() < lowestHouses)
            {
                lowestHouses = groupProp.getHouses();
            }
        }
        for (int pos : playerProps)
        {
            Property& currProp = gamep.getPropertyByPos(pos);

            if (currProp.getColorGroup() == color && currProp.getHouses() == lowestHouses && currProp.getHouses() < 5)
            {
                cout << counter << ": " << endl;
                currProp.printPropertyDetails(true);

                validProps.push_back(pos);
                counter++;
            }
        }
    }

    if (size(validProps) == 0)
    {
        cout << "\nYou have no properties eligible to purchase a house." << endl;
        return;
    }

    string choice;
    bool validChoice = false;
    do
    {
        cout << "\nEnter the number of the property you want to build on ('x' to cancel): ";
        cin >> choice;

        if (choice == "x" || choice == "X")
        {
            return;
        }

        for (int i = 0; i < size(validProps); i++)
        {
            if (choice == to_string(i + 1))
            {
                validChoice = true;
                break;
            }
        }

        if (!validChoice)
        {
            cout << "Please enter a valid number or option." << endl;
        }
    } while (!validChoice);

    int selectedPosition = validProps[stoi(choice) - 1];
    Property& selectedProp = gamep.getPropertyByPos(selectedPosition);

    int price = selectedProp.getHousePrice();

    if (selectedProp.getHouses() == 4)
    {
        cout << "\nYou must purchase a hotel instead of another house." << endl;
        cout << "Hotel price: $" << price << endl;

        if (gameBank.getHotels() == 0)
        {
            cout << "The bank has no hotels available." << endl;
            return;
        }

        if (player.getMoney() < price)
        {
            cout << "You cannot afford a hotel." << endl;
            return;
        }

        char confirm;
        cout << "\nWould you like to purchase this hotel? (y/n): ";
        cin >> confirm;
        confirm = tolower(confirm);

        if (confirm != 'y')
        {
            cout << "\nHotel purchase cancelled." << endl;
            return;
        }

        gameBank.returnHouses(player, selectedProp.getColorGroup(), selectedPosition);
        gameBank.takeHotel(player, gamep, selectedProp.getColorGroup(), selectedPosition);

        selectedProp.setHouses(5);
        player.addMoney(-price);
        cout << "\nYou purchased a hotel for " << selectedProp.getName() << " for $" << price << ". You now have $" << player.getMoney() << endl;

        return;
    }

    if (gameBank.getHouses() == 0)
    {
        cout << "\nThe bank has no houses available." << endl;
        return;
    }

    if (player.getMoney() < price)
    {
        cout << "You cannot afford a house." << endl;
        return;
    }

    gameBank.takeHouse(player, gamep, selectedProp.getColorGroup(), selectedPosition);
    selectedProp.addHouses(1);
    player.addMoney(-price);

    cout << "\nYou purchased a house for " << selectedProp.getName() << " for $" << price << ". You now have $" << player.getMoney() << endl;
}

void Game::sellHouse(Player& player)
{
    vector<int> playerProps = player.getProperties();

    if (size(playerProps) == 0)
    {
        cout << "\nYou don't own any properties." << endl;
        return;
    }

    vector<string> colorGroupsOwned;
    vector<string> colorsSearched;

    for (int pos : playerProps)
    {
        Property& currProp = gamep.getPropertyByPos(pos);

        if (currProp.getPropertyType() != "COLOR_PROPERTY")
        {
            continue;
        }

        string color = currProp.getColorGroup();

        bool alreadySearched = false;

        for (string s : colorsSearched)
        {
            if (s == color)
            {
                alreadySearched = true;
                break;
            }
        }

        if (alreadySearched)
        {
            continue;
        }

        colorsSearched.push_back(color);

        bool ownsGroup = true;
        bool hasMortgage = false;

        for (int i = 0; i < 28; i++)
        {
            Property& groupProp = gamep.getPropertyByIndex(i);

            if (groupProp.getColorGroup() == color)
            {
                if (groupProp.getOwnerNumber() != player.getTurn())
                {
                    ownsGroup = false;
                    break;
                }

                if (groupProp.getIsMortgaged())
                {
                    hasMortgage = true;
                }
            }
        }

        if (ownsGroup && !hasMortgage)
        {
            colorGroupsOwned.push_back(color);
        }
    }

    if (colorGroupsOwned.empty())
    {
        cout << "\nYou don't own a complete color group. You cannot sell buildings." << endl;
        return;
    }

    vector<int> validProps;

    cout << "\nYour properties eligible to sell a house:\n" << endl;

    int counter = 1;

    for (string color : colorGroupsOwned)
    {
        int highestHouses = 0;

        for (int i = 0; i < 28; i++)
        {
            Property& groupProp = gamep.getPropertyByIndex(i);

            if (groupProp.getColorGroup() == color &&
                groupProp.getHouses() > highestHouses)
            {
                highestHouses = groupProp.getHouses();
            }
        }

        for (int pos : playerProps)
        {
            Property& currProp = gamep.getPropertyByPos(pos);

            if (currProp.getColorGroup() == color &&
                currProp.getHouses() == highestHouses &&
                currProp.getHouses() > 0)
            {
                cout << counter << ":" << endl;
                currProp.printPropertyDetails(true);

                validProps.push_back(pos);
                counter++;
            }
        }
    }

    if (size(validProps) == 0)
    {
        cout << "\nYou have no houses or hotels to sell." << endl;
        return;
    }

    string choice;
    bool validChoice = false;

    do
    {
        cout << "\nEnter the number of the property you want to sell buildings from ('x' to cancel): ";
        cin >> choice;

        if (choice == "x" || choice == "X")
        {
            return;
        }

        for (int i = 0; i < size(validProps); i++)
        {
            if (choice == to_string(i + 1))
            {
                validChoice = true;
                break;
            }
        }

        if (!validChoice)
        {
            cout << "Please enter a valid number or option." << endl;
        }

    } while (!validChoice);

    int selectedPosition = validProps[stoi(choice) - 1];
    Property& selectedProp = gamep.getPropertyByPos(selectedPosition);

    int price = selectedProp.getHousePrice();
    int refund = price / 2;

    if (selectedProp.getHouses() == 5)
    {
        cout << "\nYou are selling the hotel on " << selectedProp.getName() << "." << endl;
        cout << "You will receive $" << refund << "." << endl;

        if (gameBank.getHouses() < 4)
        {
            cout << "\nThe bank does not have enough houses available to exchange for this hotel. You must sell all buildings in this color group at once." << endl;
            char confirm;
            cout << "Proceed? (y/n): ";
            cin >> confirm;
            confirm = tolower(confirm);

            if (confirm == 'n')
            {
                cout << "\nHotel sale cancelled." << endl;
                return;
            }
            
            for (int pos : playerProps)
            {
                Property& prop = gamep.getPropertyByPos(pos);
                if (prop.getColorGroup() == selectedProp.getColorGroup())
                {
                    int houseCount = prop.getHouses();

                    if (houseCount == 5)
                    {
                        gameBank.addHotel(player, gamep, prop.getColorGroup(), pos);
                        prop.setHouses(4);
                        houseCount = 4;
                        player.addMoney(prop.getHousePrice() / 2);
                    }

                    for (int i = 0; i < houseCount; i++)
                    {
                        gameBank.addHouse(player, gamep, prop.getColorGroup(), pos);
                        prop.addHouses(-1);
                        player.addMoney(prop.getHousePrice() / 2);
                    }
                }
            }

            cout << "\nAll buildings in the " << selectedProp.getColorGroup() << " color group have been sold." << endl;
            cout << "You now have $" << player.getMoney() << endl;

            return;
        }

        char confirm;

        cout << "\nWould you like to sell this hotel? (y/n): ";
        cin >> confirm;
        confirm = tolower(confirm);

        if (confirm != 'y')
        {
            cout << "\nHotel sale cancelled." << endl;
            return;
        }

        gameBank.addHotel(player, gamep, selectedProp.getColorGroup(), selectedPosition);
        selectedProp.setHouses(0);

        for (int i = 0; i < 4; i++)
        {
            gameBank.takeHouse(player, gamep, selectedProp.getColorGroup(), selectedPosition);
            selectedProp.addHouses(1);
        }

        player.addMoney(refund);

        cout << "\nYou sold the hotel on " << selectedProp.getName() << " and received $" << refund << "." << endl;
        cout << "The property now has four houses." << endl;
        cout << "You now have $" << player.getMoney() << endl;

        return;
    }

    cout << "\nYou are selling one house on " << selectedProp.getName() << "." << endl;
    cout << "You will receive $" << refund << "." << endl;

    char confirm;
    cout << "\nWould you like to sell this house? (y/n): ";
    cin >> confirm;
    confirm = tolower(confirm);

    if (confirm != 'y')
    {
        cout << "\nHouse sale cancelled." << endl;
        return;
    }

    gameBank.addHouse(player, gamep, selectedProp.getColorGroup(), selectedPosition);
    selectedProp.addHouses(-1);
    player.addMoney(refund);

    cout << "\nYou sold one house on " << selectedProp.getName() << " and received $" << refund << "." << endl;
    cout << "You now have $" << player.getMoney() << endl;
}

void Game::mortgage(Player& player)
{
    vector<int> props = player.getProperties();
    if (size(props) == 0)
    {
        cout << "You have no properties to mortgage." << endl;
        return;
    }

    cout << "\nYour properties:\n" << endl;
    for (int i = 0; i < size(props); i++)
    {
        Property& prop = gamep.getPropertyByPos(props[i]);

        cout << i + 1 << ": ";
        prop.printPropertyDetails(true);
    }
        
    string choice;
    bool validChoice = false;
    do
    {
        cout << "\nEnter the number of the property you want to mortgage ('x' to cancel ): ";
        cin >> choice;

        if (choice == "x" || choice == "X")
        {
            return;
        }

        for (int i = 0; i < size(props); i++)
        {
            if (choice == to_string(i + 1))
            {
                validChoice = true;
                break;
            }
        }

        if (!validChoice)
        {
            cout << "Please enter a valid number or option." << endl;
        }
    } while (!validChoice);

    int selectedPosition = props[stoi(choice) - 1];
    Property& mortgageProp = gamep.getPropertyByPos(selectedPosition);

    if (mortgageProp.getIsMortgaged())
    {
        cout << "\n" << mortgageProp.getName() << " is already mortgaged." << endl;
        return;
    }

    string color = mortgageProp.getColorGroup();
    int houses = 0;
    for (int pos : props)
    {
        Property& prop = gamep.getPropertyByPos(pos);

        if (prop.getColorGroup() == color)
        {
            houses += prop.getHouses();
        }
    }

    if (houses == 0)
    {
        mortgageProp.setIsMortgaged(true);
        player.addMoney(mortgageProp.getMortgageValue());
        player.addMortgagedProperty(mortgageProp.getPosition());
        cout << "\n" << mortgageProp.getName() << " has been mortgaged. You gained $" << mortgageProp.getMortgageValue() << endl;
        cout << "You now have $" << player.getMoney() << endl;
    }
    else
    {
        cout << "\nYou must sell houses in the " << color << " color group before mortgaging this property." << endl;
    }
}

void Game::unmortgage(Player& player)
{
    vector<int> mortgagedProps = player.getMortgagedProperties();

    if (mortgagedProps.empty())
    {
        cout << "\nYou do not have any mortgaged properties." << endl;
        return;
    }

    cout << "\nYour mortgaged properties:\n" << endl;

    for (int i = 0; i < size(mortgagedProps); i++)
    {
        Property& prop = gamep.getPropertyByPos(mortgagedProps[i]);

        int mortgageValue = prop.getMortgageValue();
        int unmortgageCost = mortgageValue + mortgageValue / 10;

        cout << i + 1 << ": " << prop.getName() << endl;
        cout << "\tMortgage value: $" << mortgageValue << endl;
        cout << "\tUnmortgage cost: $" << unmortgageCost << endl;
        cout << "\tYour money: $" << player.getMoney() << endl;
        cout << endl;
    }

    string choice;
    bool validChoice = false;
    do
    {
        cout << "Enter the number of the property you want to unmortgage ('x' to cancel): ";
        cin >> choice;

        if (choice == "x" || choice == "X")
        {
            cout << "\nUnmortgaging cancelled." << endl;
            return;
        }

        for (int i = 0; i < size(mortgagedProps); i++)
        {
            if (choice == to_string(i + 1))
            {
                validChoice = true;
                break;
            }
        }

        if (!validChoice)
        {
            cout << "Please enter a valid number or option." << endl;
        }

    } while (!validChoice);

    int selectedPosition = mortgagedProps[stoi(choice) - 1];
    Property& selectedProp = gamep.getPropertyByPos(selectedPosition);

    int mortgageValue = selectedProp.getMortgageValue();
    int cost = mortgageValue + mortgageValue / 10;

    if (player.getMoney() < cost)
    {
        cout << "\nYou cannot afford to unmortgage " << selectedProp.getName() << "." << endl;
        cout << "You need $" << cost << ", but you only have $" << player.getMoney() << "." << endl;
        return;
    }

    char confirm;
    cout << "\nUnmortgage " << selectedProp.getName() << " for $" << cost << "? (y/n): ";
    cin >> confirm;
    confirm = tolower(confirm);

    if (confirm != 'y')
    {
        cout << "\nUnmortgaging cancelled." << endl;
        return;
    }

    player.addMoney(-cost);
    selectedProp.setIsMortgaged(false);
    player.removeMortgagedProperty(selectedPosition);

    cout << "\n" << selectedProp.getName() << " has been unmortgaged!" << endl;
    cout << "You paid $" << cost << "." << endl;
    cout << "You now have $" << player.getMoney() << endl;
}

void Game::viewProperties(Player& player)
{
    vector<int> props = player.getProperties();
    if (size(props) == 0)
    {
        cout << "\nYou have no properties." << endl;
    }
    for (int i = 0; i < size(props); i++)
    {
        Property prop = gamep.getPropertyByPos(props[i]);
        prop.printPropertyDetails(true);
    }
}

void Game::landedOnProperty(Player& player, Property& prop, int rentMultiplier)
{
    if (prop.getIsOwned() == false)
    {
        propertyDecision(player, prop);
    }
    else if (prop.getOwnerNumber() != player.getTurn() && prop.getIsMortgaged() == true)
    {
        cout << "\nThis property is owned and mortgaged by another player." << endl;
    }
    else if (prop.getOwnerNumber() != player.getTurn() && prop.getIsMortgaged() == false)
    {
        int rent;
        if (prop.getPropertyType() == "UTILITY")
        {
            if (rentMultiplier == 0)
            {
                rent = diceRoll * 10;
            }
            else
            {
                int utils = players[prop.getOwnerNumber()].getUtilitiesOwned();
                if (utils == 1)
                {
                    rent = diceRoll * 4;
                }
                else
                {
                    rent = diceRoll * 10;
                }
            }
        }
        else if (prop.getPropertyType() == "RAILROAD")
        {
            int railroadsOwned = 0;

            vector<int> ownerProps = players[prop.getOwnerNumber()].getProperties();
            for (int pos : ownerProps)
            {
                Property& ownerProp = gamep.getPropertyByPos(pos);
                if (ownerProp.getPropertyType() == "RAILROAD")
                {
                    railroadsOwned++;
                }
            }

            switch (railroadsOwned)
            {
                case 1:
                    rent = 25;
                    break;
                case 2:
                    rent = 50;
                    break;
                case 3:
                    rent = 100;
                    break;
                case 4:
                    rent = 200;
                    break;
                default:
                    rent = 0;
                    break;
            }

            rent *= rentMultiplier;
        }
        else
        {
            rent = prop.getRent() * rentMultiplier;
        }
        cout << "\nThis property is owned by " << players[prop.getOwnerNumber()].getName() << ". You must pay $" << rent << "." << endl;
        if (player.getMoney() < rent)
        {
            cout << "\nYou do not have enough money to pay the rent." << endl;
            poorOptions(player, rent, false, &players[prop.getOwnerNumber()]);

            if (player.getIsBankrupt())
            {
                return;
            }

            if (player.getMoney() < rent)
            {
                cout << "\nYou still cannot afford the rent." << endl;
                return;
            }
        }
        string choice = "";
        cout << "Proceed? (enter any character): ";
        cin >> choice;

        player.addMoney(-rent);
        players[prop.getOwnerNumber()].addMoney(rent);

        cout << "You paid $" << rent << ". You now have $" << player.getMoney() << endl;
    }
    else if (prop.getOwnerNumber() == player.getTurn())
    {
        cout << "\nYou own this property." << endl;
    }
}

void Game::propertyDecision(Player& player, Property& prop)
{
    prop.printPropertyDetails(false);

    int propertyCost = prop.getPurchasePrice();
    if (player.getMoney() < propertyCost)
    {
        cout << "\nYou cannot afford this property." << endl;

        char choice;
        int attempts = 0;
        do
        {
            if (attempts > 0)
            {
                cout << "Please choose a valid option." << endl;
            }

            cout << "Would you like to view your options to afford the property? y/n: ";
            cin >> choice;
            choice = tolower(choice);
            attempts++;

        } while (choice != 'y' && choice != 'n');

        if (choice == 'n')
        {
            cout << "\nYou declined to purchase " << prop.getName() << "." << endl;
            return;
        }

        poorOptions(player, propertyCost, true);

        if (player.getIsBankrupt() || player.getMoney() < propertyCost)
        {
            return;
        }
    }

    cout << "\nYou can afford this property. If you purchase it, you will have $" << player.getMoney() - propertyCost << " remaining." << endl;

    char choice;
    int attempts = 0;
    do
    {
        if (attempts > 0)
        {
            cout << "Please choose a valid option." << endl;
        }

        cout << "Would you like to buy this property? y/n: ";
        cin >> choice;
        choice = tolower(choice);
        attempts++;

    } while (choice != 'y' && choice != 'n');

    if (choice == 'y')
    {
        player.addMoney(-propertyCost);
        prop.setOwner(player.getTurn());
        player.addProperty(prop.getPosition());

        cout << "\nProperty purchased!" << endl;
        cout << "You now have $" << player.getMoney() << "\n" << endl;
    }
    else
    {
        cout << "\nYou declined to purchase " << prop.getName() << "." << endl;
    }
}

void Game::poorOptions(Player& player, int price, bool canDecline, Player* creditor)
{
    vector<int> playerProps = player.getProperties();
    char choice = ' ';
    while (!player.getIsBankrupt() && 
            player.getMoney() < price && 
            (!canDecline || choice != 'd'))
    {
        cout << "\nYou have the following options to meet your financial needs:" << endl;
        cout << "\tv) View your properties" << endl;

        //determine whether the player can mortgage any properties
        bool canMortgageProperty = canMortgage(player);
        if (canMortgageProperty) {cout << "\tm) Mortgage a property" << endl;}

        //calculate the least number of houses to sell to have enough money
        bool canSell = canSellHouse(player);
        if (canSell) {cout << "\ts) Sell houses (each house gives back half the purchase price per house)" << endl;}

        if (canDecline)
        {
            cout << "\td) Decline" << endl;
        }
        else if (!canDecline && (size(player.getProperties()) == size(player.getMortgagedProperties())) && !canSell)
        {
            cout << "\tx) Declare bankruptcy (you lose the game)" << endl;
        }

        int attempts = 0;
        do
        {
            if (attempts > 0)
            {
                cout << "Please enter a valid option." << endl;
            }
            cout << "\nHow would you like to proceed?: ";
            cin >> choice;
            choice = tolower(choice);
            attempts++;
        } while (choice != 'v' && 
            choice != 'm' && 
            (choice != 's' || !canSell) && 
            (choice != 'd' || !canDecline) && 
            (choice != 'x' || canDecline || 
                (size(player.getProperties()) != size(player.getMortgagedProperties()) || 
                canSell)));

        switch (choice)
        {
            case 'v':
                viewProperties(player);
                break;
            case 'm':
                mortgage(player);
                break;
            case 's':
                sellHouse(player);
                break;
            case 'd':
                break;
            case 'x':
                if (creditor != nullptr)
                {
                    declareBankruptcy(player, *creditor);
                }
                else
                {
                    declareBankruptcy(player);
                }
                break;
            default:
                break;
        }
    }
}

bool Game::canMortgage(Player& player)
{
    vector<int> playerProps = player.getProperties();
    bool canMortgage = false;
    for (int pos : playerProps)
    {
        Property& prop = gamep.getPropertyByPos(pos);
        if (prop.getIsMortgaged())
        {
            continue; 
        }

        if (prop.getPropertyType() != "COLOR_PROPERTY")
        {
            canMortgage = true;
            break;
        }

        if (gamep.getHousesInGroup(prop.getColorGroup()) == 0)
        {
            canMortgage = true;
            break;
        }
    }
    return canMortgage;
}

bool Game::canSellHouse(Player& player)
{
    vector<int> playerProps = player.getProperties();
    bool canSell = false;
    for (int pos : playerProps)
    {
        Property& prop = gamep.getPropertyByPos(pos);
        if (prop.getPropertyType() == "COLOR_PROPERTY" && prop.getHouses() > 0)
        {
            canSell = true;
            break;
        }
    }
    return canSell;
}

void Game::declareBankruptcy(Player& player)
{
    cout << "\n" << player.getName() << " has declared bankruptcy!" << endl;

    vector<int> playerProps = player.getProperties();

    for (int pos : playerProps)
    {
        Property& prop = gamep.getPropertyByPos(pos);

        int buildings = prop.getHouses();

        if (buildings == 5)
        {
            gameBank.addHotel(player, gamep, prop.getColorGroup(), pos);

            prop.setHouses(0);
        }
        else
        {
            for (int i = 0; i < buildings; i++)
            {
                gameBank.addHouse(player, gamep, prop.getColorGroup(), pos);

                prop.addHouses(-1);
            }
        }
    }

    for (int pos : playerProps)
    {
        Property& prop = gamep.getPropertyByPos(pos);

        prop.clearOwner();
        prop.setIsMortgaged(false);

        player.removeProperty(pos);
        player.removeMortgagedProperty(pos);
    }

    player.addMoney(-player.getMoney());
    player.setIsBankrupt(true);

    cout << "\nAll properties have been returned to the bank." << endl;
    cout << player.getName() << " is out of the game." << endl;
}

void Game::declareBankruptcy(Player& player, Player& playerOwed)
{
    cout << "\n" << player.getName() << " has declared bankruptcy!" << endl;
    cout << playerOwed.getName() << " receives their remaining assets." << endl;

    vector<int> playerProps = player.getProperties();
    vector<int> mortgagedProps = player.getMortgagedProperties();

    for (int pos : playerProps)
    {
        Property& prop = gamep.getPropertyByPos(pos);

        int buildings = prop.getHouses();

        if (buildings == 5)
        {
            gameBank.addHotel(player, gamep, prop.getColorGroup(), pos);
            prop.setHouses(0);
            player.addMoney(prop.getHousePrice() / 2);
        }
        else
        {
            for (int i = 0; i < buildings; i++)
            {
                gameBank.addHouse(player, gamep, prop.getColorGroup(), pos);
                prop.addHouses(-1);
                player.addMoney(prop.getHousePrice() / 2);
            }
        }
    }

    for (int pos : playerProps)
    {
        Property& prop = gamep.getPropertyByPos(pos);

        prop.setOwner(playerOwed.getTurn());
        playerOwed.addProperty(pos);
        player.removeProperty(pos);
    }

    for (int pos : mortgagedProps)
    {
        playerOwed.addMortgagedProperty(pos);
        player.removeMortgagedProperty(pos);
    }

    int remainingMoney = player.getMoney();
    playerOwed.addMoney(remainingMoney);
    player.addMoney(-remainingMoney);

    player.setIsBankrupt(true);

    cout << "\nAll properties and $" << remainingMoney << " have been transferred to " << playerOwed.getName() << "." << endl;
    cout << player.getName() << " is out of the game." << endl;
}

/*
void Game::giveBrown(Player& player)
{
    player.addProperty(1);
    gamep.getPropertyByPos(1).setOwner(player.getTurn());
    player.addProperty(3);
    gamep.getPropertyByPos(3).setOwner(player.getTurn());
}
*/