#include "Game.h"

#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;

int main()
{
    int numPlayers;
    cout << "Welcome to Monopoly!\n\nHow many players are there? (2-8 allowed): ";
    cin >> numPlayers;
    vector<Player> players;
    for (int i = 0; i < numPlayers; i++)
    {
        string name;
        cout << "Player " << i + 1 << " name: ";
        cin >> name;

        players.push_back(Player(name));
    }

    //shuffle player order
    unsigned seed = chrono::high_resolution_clock::now().time_since_epoch().count();
    mt19937 g(seed);
    shuffle(players.begin(), players.end(), g);
    for (int i = 0; i < numPlayers; i++)
    {
        players[i].setTurn(i);
        cout << players[i].getName() << " turn " << players[i].getTurn() + 1 << ", ";
    }

    Game monopoly = Game(players);
    monopoly.startGame();

    return 0;
}