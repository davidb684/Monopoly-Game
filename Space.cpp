#include "Space.h"

Space::Space()
{
    position = 0;
    name = "";
    type = "";
}

Space::Space(int pos, string spaceName, string spaceType)
{
    position = pos;
    name = spaceName;
    type = spaceType;
}

int Space::getPosition()
{
    return position;
}

string Space::getName()
{
    return name;
}

string Space::getType()
{
    return type;
}