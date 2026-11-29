#include "Property.h"

#include <iostream>
#include <algorithm>
#include <cctype>

using namespace std;

//default constructor
Property::Property()
{
    name = "";
    position = 0;
    propertyType = "";
    color = "";
    purchasePrice = 0;
    housePrice = 0;
    hotelPrice = 0;
    mortgageValue = 0;
    baseRent = 0;
    rentOneHouse = 0;
    rentTwoHouses = 0;
    rentThreeHouses = 0;
    rentFourHouses = 0;
    rentHotel = 0;

    isOwned = false;
    playerOwner = -1;
    isMortgaged = false;
    houses = 0;
}

//constructor with parameters
Property::Property(
    string pName,
    int pPosition,
    string pPropertyType,
    string pColor,
    int pPurchasePrice,
    int pHousePrice,
    int pHotelPrice,
    int pMortgageValue,
    int pBaseRent,
    int pRentOneHouse,
    int pRentTwoHouses,
    int pRentThreeHouses,
    int pRentFourHouses,
    int pRentHotel
)
{
    name = pName;
    position = pPosition;
    propertyType = pPropertyType;
    color = pColor;
    purchasePrice = pPurchasePrice;
    housePrice = pHousePrice;
    hotelPrice = pHotelPrice;
    mortgageValue = pMortgageValue;
    baseRent = pBaseRent;
    rentOneHouse = pRentOneHouse;
    rentTwoHouses = pRentTwoHouses;
    rentThreeHouses = pRentThreeHouses;
    rentFourHouses = pRentFourHouses;
    rentHotel = pRentHotel;

    isOwned = false;
    playerOwner = -1;
    isMortgaged = false;
    houses = 0;
}

//getters
string Property::getName()
{
    return name;
}
int Property::getPosition()
{
    return position;
}
string Property::getPropertyType()
{
    return propertyType;
}
string Property::getColorGroup()
{
    return color;
}
int Property::getPurchasePrice()
{
    return purchasePrice;
}
int Property::getHousePrice()
{
    return housePrice;
}
int Property::getMortgageValue()
{
    return mortgageValue;
}
int Property::getRent()
{
    switch(houses)
    {
        case 0:
            return baseRent;
            break;
        case 1:
            return rentOneHouse;
            break;
        case 2:
            return rentTwoHouses;
            break;
        case 3:
            return rentThreeHouses;
            break;
        case 4:
            return rentFourHouses;
            break;
        case 5:
            return rentHotel;
            break;
        default:
            return 0;
    }
}
bool Property::getIsOwned()
{
    return isOwned;
}
int Property::getOwnerNumber()
{
    return playerOwner;
}
bool Property::getIsMortgaged()
{
    return isMortgaged;
}
int Property::getHouses()
{
    return houses;
}
bool Property::getHasHotel()
{
    return houses == 5;
}

//setters
void Property::setOwner(int ownerIndex)
{
    playerOwner = ownerIndex;
    isOwned = (ownerIndex != -1);
}
void Property::clearOwner()
{
    isOwned = false;
    playerOwner = -1;
}
void Property::setIsMortgaged(bool b)
{
    isMortgaged = b;
}
void Property::setHouses(int numHouses)
{
    houses = numHouses;
}
void Property::addHouses(int numHouses)
{
    houses += numHouses;
}

//other
void Property::printPropertyDetails(bool showHouses)
{
    if (!showHouses)
    {
        cout << "Price: $" << purchasePrice << "\n" << endl;
    }
    if (propertyType == "COLOR_PROPERTY")
    {
        cout << (showHouses ? "\t" : "") << name << " (" << color << ")" << endl;
        cout << "\n" << (showHouses ? "\t" : "") << "    RENT $" << baseRent << endl;
        cout << "\n" << (showHouses ? "\t" : "") << "With 1 house.... $" << rentOneHouse << endl;
        cout << (showHouses ? "\t" : "") << "With 2 houses.... $" << rentTwoHouses << endl;
        cout << (showHouses ? "\t" : "") << "With 3 houses.... $" << rentThreeHouses << endl;
        cout << (showHouses ? "\t" : "") << "With 4 houses.... $" << rentFourHouses << endl;
        cout << (showHouses ? "\t" : "") <<"    With HOTEL $" << rentHotel << endl;
        cout << "\n" << (showHouses ? "\t" : "") << "Mortgage Value $" << mortgageValue << endl;
        cout << (showHouses ? "\t" : "") << "Houses cost $" << housePrice << " each" << endl;
        cout << (showHouses ? "\t" : "") << "Hotels cost 5 Houses" << endl;
        if (showHouses)
        {
            cout << "\n\tHouses: " << houses << endl;
            cout << "\tHotels: " << (houses == 5 ? "1" : "0") << endl;
            cout << "\n\n";
        }
    }
    else if (propertyType == "RAILROAD")
    {
        cout << (showHouses ? "\t" : "") << name << endl;
        cout << (showHouses ? "\t" : "") << "RENT ...........$" << baseRent << endl;
        cout << (showHouses ? "\t" : "") << "2 R.R. ...........$" << rentOneHouse << endl;
        cout << (showHouses ? "\t" : "") << "3 R.R. ...........$" << rentTwoHouses << endl;
        cout << (showHouses ? "\t" : "") << "4 R.R. ...........$" << rentThreeHouses << endl;
        cout << "\n" << (showHouses ? "\t" : "") << "Mortagage Value $" << mortgageValue << endl;
    }
    else if (propertyType == "UTILITY")
    {
        cout << (showHouses ? "\t" : "") << name << endl;
        cout << (showHouses ? "\t" : "") << "If one \"utility\" is owned\nrent is 4 times amount\nshown on dice.\nIf both \"utilities\" are\nowned rent is 10 times amount shown on dice." << endl;
        cout << "\n" << (showHouses ? "\t" : "") << "Mortgage Value $" << mortgageValue << endl;
    }

    if (isMortgaged)
    {
        cout << "\n^^THIS PROPERTY IS MORTGAGED^^" << endl;
    }
}