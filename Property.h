#ifndef PROPERTY_H
#define PROPERTY_H

#include <string>

using namespace std;

class Property
{
    private:
        //property
        string name;
        int position;
        string propertyType;
        string color;

        //prices
        int purchasePrice;
        int housePrice;
        int hotelPrice;
        int mortgageValue;

        //rents
        int baseRent;
        int rentOneHouse;
        int rentTwoHouses;
        int rentThreeHouses;
        int rentFourHouses;
        int rentHotel;

        //status
        bool isOwned;
        int playerOwner;
        bool isMortgaged;
        int houses;
    public:
        Property();
        Property(
            string name,
            int position,
            string propertyType,
            string color,
            int purchasePrice,
            int housePrice,
            int hotelPrice,
            int mortgageValue,
            int baseRent,
            int rentOneHouse,
            int rentTwoHouses,
            int rentThreeHouses,
            int rentFourHouses,
            int rentHotel
        );

        //getters
        string getName();
        int getPosition();
        string getPropertyType();
        string getColorGroup();
        int getPurchasePrice();
        int getHousePrice();
        int getMortgageValue();
        int getRent();
        bool getIsOwned();
        int getOwnerNumber();
        bool getIsMortgaged();
        int getHouses();
        bool getHasHotel();

        //setters
        void setOwner(int ownerIndex);
        void clearOwner();
        void setIsMortgaged(bool b);
        void setHouses(int numHouses);
        void addHouses(int numHouses);

        //other
        void printPropertyDetails(bool showHouses);
};

#endif