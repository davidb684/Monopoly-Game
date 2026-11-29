#include "Properties.h"

Properties::Properties()
{
    /*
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
    */

    /*
    Types:
    -COLOR_PROPERTY
    -RAILROAD
    -UTILITY
    */
    
    props[0] = Property(
        "Mediterranean Avenue",
        1,
        "COLOR_PROPERTY",
        "Brown", 
        60, 50, 50, 30, 2, 10, 30, 90, 160, 250
    );
    props[1] = Property(
        "Baltic Avenue",
        3,
        "COLOR_PROPERTY",
        "Brown", 
        60, 50, 50, 30, 4, 20, 60, 180, 320, 450
    );
    props[2] = Property(
        "Reading Railroad",
        5,
        "RAILROAD",
        "",
        200, 0, 0, 100, 25, 50, 100, 200, 0, 0
    );
    props[3] = Property(
        "Oriental Avenue",
        6,
        "COLOR_PROPERTY",
        "Light Blue",
        100, 50, 50, 50, 6, 30, 90, 270, 400, 550
    );
    props[4] = Property(
        "Vermont Avenue",
        8,
        "COLOR_PROPERTY",
        "Light Blue",
        100, 50, 50, 50, 6, 30, 90, 270, 400, 550
    );
    props[5] = Property(
        "Connecticut Avenue",
        9,
        "COLOR_PROPERTY",
        "Light Blue",
        100, 50, 50, 60, 8, 40, 100, 300, 450, 600
    );
    props[6] = Property(
        "St. Charles Place",
        11, 
        "COLOR_PROPERTY",
        "Pink",
        140, 100, 100, 70, 10, 50, 150, 450, 625, 750
    );
    props[7] = Property(
        "Electric Company",
        12,
        "UTILITY",
        "",
        150, 0, 0, 75, 0, 0, 0, 0, 0, 0
    );
    props[8] = Property(
        "States Avenue",
        13,
        "COLOR_PROPERTY",
        "Pink",
        140, 100, 100, 70, 10, 50, 150, 450, 625, 750
    );
    props[9] = Property(
        "Virginia Avenue",
        14,
        "COLOR_PROPERTY",
        "Pink",
        160, 100, 100, 80, 12, 60, 180, 500, 700, 900
    );
    props[10] = Property(
        "Pennsylvania Railroad",
        15,
        "RAILROAD",
        "",
        200, 0, 0, 100, 25, 50, 100, 200, 0, 0
    );
    props[11] = Property(
        "St. James Place",
        16,
        "COLOR_PROPERTY",
        "Orange",
        180, 100, 100, 90, 14, 70, 200, 550, 750, 950
    );
    props[12] = Property(
        "Tennessee Avenue",
        18, 
        "COLOR_PROPERTY",
        "Orange",
        180, 100, 100, 90, 14, 70, 200, 550, 750, 950
    );
    props[13] = Property(
        "New York Avenue",
        19,
        "COLOR_PROPERTY",
        "Orange",
        200, 100, 100, 100, 16, 80, 220, 600, 800, 1000
    );
    props[14] = Property(
        "Kentucky Avenue",
        21, 
        "COLOR_PROPERTY",
        "Red",
        220, 150, 150, 110, 18, 90, 250, 700, 875, 1050
    );
    props[15] = Property(
        "Indiana Avenue",
        23,
        "COLOR_PROPERTY",
        "Red",
        220, 150, 150, 110, 18, 90, 250, 700, 875, 1050
    );
    props[16] = Property(
        "Illinois Avenue",
        24,
        "COLOR_PROPERTY",
        "Red",
        240, 150, 150, 120, 20, 100, 300, 750, 925, 1100
    );
    props[17] = Property(
        "B. & O. Railroad",
        25,
        "RAILROAD",
        "",
        200, 0, 0, 100, 25, 50, 100, 200, 0, 0
    );
    props[18] = Property(
        "Atlantic Avenue",
        26,
        "COLOR_PROPERTY",
        "Yellow",
        260, 150, 150, 130, 22, 110, 330, 800, 975, 1150
    );
    props[19] = Property(
        "Ventnor Avenue",
        27,
        "COLOR_PROPERTY",
        "Yellow",
        260, 150, 150, 130, 22, 110, 330, 800, 975, 1150
    );
    props[20] = Property(
        "Water Works",
        28,
        "UTILITY",
        "",
        150, 0, 0, 75, 0, 0, 0, 0, 0, 0
    );
    props[21] = Property(
        "Marvin Gardens",
        29,
        "COLOR_PROPERTY",
        "Yellow",
        280, 150, 150, 140, 24, 120, 360, 850, 1025, 1200
    );
    props[22] = Property(
        "Pacific Avenue", 
        31,
        "COLOR_PROPERTY",
        "Green",
        300, 200, 200, 150, 26, 130, 390, 900, 1100, 1275
    );
    props[23] = Property(
        "North Carolina Avenue",
        32,
        "COLOR_PROPERTY",
        "Green",
        300, 200, 200, 150, 26, 130, 390, 900, 1100, 1275
    );
    props[24] = Property(
        "Pennsylvania Avenue",
        34,
        "COLOR_PROPERTY",
        "Green",
        320, 200, 200, 160, 28, 150, 450, 1000, 1200, 1400
    );
    props[25] = Property(
        "Short Line Railroad",
        35,
        "RAILROAD",
        "",
        200, 0, 0, 100, 25, 50, 100, 200, 0, 0
    );
    props[26] = Property(
        "Park Place",
        37,
        "COLOR_PROPERTY",
        "Dark Blue",
        350, 200, 200, 175, 35, 175, 500, 1100, 1300, 1500
    );
    props[27] = Property(
        "Boardwalk",
        39,
        "COLOR_PROPERTY",
        "Dark Blue",
        400, 200, 200, 200, 50, 200, 600, 1400, 1700, 2000
    );

    empty = Property();
}

Property& Properties::getPropertyByIndex(int i)
{
    return props[i];
}

Property& Properties::getPropertyByName(string name)
{
    for (Property& prop : props)
    {
        if (prop.getName() == name)
        {
            return prop;
        }
    }
    return empty;
}

Property& Properties::getPropertyByPos(int pos)
{
    for (Property& prop : props)
    {
        if (prop.getPosition() == pos)
        {
            return prop;
        }
    }
    return empty;
}

int Properties::getHousesInGroup(string colorGroup)
{
    int houses = 0;
    for (Property prop : props)
    {
        if (prop.getColorGroup() == colorGroup)
        {
            houses += prop.getHouses();
        }
    }
    return houses;
}