#include "Board.h"

Board::Board()
{
    /*
    Types:
    -GO
    -PROPERTY
    -RAILROAD
    -UTILITY
    -CHANCE
    -COMMUNITY_CHEST
    -TAX
    -JAIL
    -GO_TO_JAIL
    -FREE_PARKING
    */

    spaces[0] = Space(0, "GO", "GO");
    spaces[1] = Space(1, "Mediterranean Avenue", "PROPERTY");
    spaces[2] = Space(2, "Community Chest", "COMMUNITY_CHEST");
    spaces[3] = Space(3, "Baltic Avenue", "PROPERTY");
    spaces[4] = Space(4, "Income Tax", "TAX");
    spaces[5] = Space(5, "Reading Railroad", "RAILROAD");
    spaces[6] = Space(6, "Oriental Avenue", "PROPERTY");
    spaces[7] = Space(7, "Chance", "CHANCE");
    spaces[8] = Space(8, "Vermont Avenue", "PROPERTY");
    spaces[9] = Space(9, "Connecticut Avenue", "PROPERTY");
    spaces[10] = Space(10, "Jail/Just Visiting", "JAIL");
    spaces[11] = Space(11, "St. Charles Place", "PROPERTY");
    spaces[12] = Space(12, "Electric Company", "UTILITY");
    spaces[13] = Space(13, "States Avenue", "PROPERTY");
    spaces[14] = Space(14, "Virginia Avenue", "PROPERTY");
    spaces[15] = Space(15, "Pennsylvania Railroad", "RAILROAD");
    spaces[16] = Space(16, "St. James Place", "PROPERTY");
    spaces[17] = Space(17, "Community Chest", "COMMUNITY_CHEST");
    spaces[18] = Space(18, "Tennessee Avenue", "PROPERTY");
    spaces[19] = Space(19, "New York Avenue", "PROPERTY");
    spaces[20] = Space(20, "Free Parking", "FREE_PARKING");
    spaces[21] = Space(21, "Kentucky Avenue", "PROPERTY");
    spaces[22] = Space(22, "Chance", "CHANCE");
    spaces[23] = Space(23, "Indiana Avenue", "PROPERTY");
    spaces[24] = Space(24, "Illinois Avenue", "PROPERTY");
    spaces[25] = Space(25, "B. & O. Railroad", "RAILROAD");
    spaces[26] = Space(26, "Atlantic Avenue", "PROPERTY");
    spaces[27] = Space(27, "Ventnor Avenue", "PROPERTY");
    spaces[28] = Space(28, "Water Works", "UTILITY");
    spaces[29] = Space(29, "Marvin Gardens", "PROPERTY");
    spaces[30] = Space(30, "Go to Jail", "GO_TO_JAIL");
    spaces[31] = Space(31, "Pacific Avenue", "PROPERTY");
    spaces[32] = Space(32, "North Carolina Avenue", "PROPERTY");
    spaces[33] = Space(33, "Community Chest", "COMMUNITY_CHEST");
    spaces[34] = Space(34, "Pennsylvania Avenue", "PROPERTY");
    spaces[35] = Space(35, "Short Line Railroad", "RAILROAD");
    spaces[36] = Space(36, "Chance", "CHANCE");
    spaces[37] = Space(37, "Park Place", "PROPERTY");
    spaces[38] = Space(38, "Luxury Tax", "TAX");
    spaces[39] = Space(39, "Boardwalk", "PROPERTY");
}

Space Board::getSpace(int i)
{
    return spaces[i];
}