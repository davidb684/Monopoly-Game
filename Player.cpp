#include "Player.h"

#include <algorithm>

Player::Player(string playerName)
{
    name = playerName;
    money = 1500;
    position = 0;
    turn = -1;
    properties = {};
    mortgagedProperties = {};
    utilitiesOwned = 0;
    isInJail = false;
    jailTurns = 0;
    getOutOfJailCards = 0;
    isBankrupt = 0;
}

//getters
string Player::getName()
{
    return name;
}
int Player::getMoney()
{
    return money;
}
int Player::getPosition()
{
    return position;
}
int Player::getTurn()
{
    return turn;
}
vector<int> Player::getProperties()
{
    return properties;
}
vector<int> Player::getMortgagedProperties()
{
    return mortgagedProperties;
}
int Player::getUtilitiesOwned()
{
    return utilitiesOwned;
}
int Player::getJailCards()
{
    return getOutOfJailCards;
}
bool Player::getIsInJail()
{
    return isInJail;
}
int Player::getJailTurns()
{
    return jailTurns;
}
bool Player::getIsBankrupt()
{
    return isBankrupt;
}

//setters
void Player::setTurn(int t)
{
    turn = t;
}
void Player::changePosition(int num)
{
    position += num;
}
void Player::setPosition(int num)
{
    position = num;
}
void Player::addMoney(int amount)
{
    money += amount;
}
void Player::addProperty(int position)
{
    properties.push_back(position);
}
void Player::addMortgagedProperty(int position)
{
    mortgagedProperties.push_back(position);
}
void Player::removeProperty(int position)
{
    properties.erase(
        remove(properties.begin(), properties.end(), position),
        properties.end()
    );
}
void Player::removeMortgagedProperty(int position)
{
    mortgagedProperties.erase(
        remove(mortgagedProperties.begin(), mortgagedProperties.end(), position),
        mortgagedProperties.end()
    );
}
void Player::addUtilitiesOwned(int num)
{
    utilitiesOwned += num;
}
void Player::addJailCards(int num)
{
    getOutOfJailCards += num;
}
void Player::setJailStatus(bool jailed)
{
    isInJail = jailed;
}
void Player::addJailTurns(int num)
{
    jailTurns += num;
}
void Player::setJailTurns(int num)
{
    jailTurns = num;
}
void Player::setIsBankrupt(bool bankrupt)
{
    isBankrupt = bankrupt;
}