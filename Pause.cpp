#include "Pause.h"

#include <iostream>

using namespace std;

Pause::Pause()
{
    
}

void Pause::pauseSecs(int seconds)
{
    this_thread::sleep_for(chrono::seconds(seconds));
}

void Pause::pauseMilli(long millis)
{
    this_thread::sleep_for(chrono::milliseconds(millis));
}

void Pause::dots()
{
    for (int i = 0; i < 3; i++)
    {
        pauseMilli(250);
        cout << "." << flush;
    }
    pauseMilli(500);
}