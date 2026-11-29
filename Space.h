#ifndef SPACE_H
#define SPACE_H

#include <string>

using namespace std;

class Space
{
    private:
        int position;
        string name;
        string type;
    public:
        Space();    
        Space(int position, string name, string type);

        int getPosition();
        string getName();
        string getType();
};

#endif