#ifndef PAUSE_H
#define PAUSE_H

#include <thread>
#include <chrono>

class Pause
{
    private:
    public:
        Pause();

        void pauseSecs(int seconds);
        void pauseMilli(long millis);
        void dots();
};

#endif