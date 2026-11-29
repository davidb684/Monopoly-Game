#ifndef PROPERTIES_H
#define PROPERTIES_H

#include "Property.h"
#include <string>

using namespace std;

class Properties
{
    private:
        Property props[28];
        Property empty;
    public:
        Properties();

        Property& getPropertyByIndex(int index);
        Property& getPropertyByName(string name);
        Property& getPropertyByPos(int pos);
        int getHousesInGroup(string colorGroup);
};

#endif