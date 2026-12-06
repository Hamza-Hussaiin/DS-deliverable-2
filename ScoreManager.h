#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include <cmath>
#include <ctime>

class ScoreManager
{
private:
    int heat;
    int heatlimit;
    int mistakes;
    int stars;
    clock_t starttime;

public:
    ScoreManager()
    {
        heat = 0;
        heatlimit = 0;
        mistakes = 0;
        stars = 0;
        starttime = clock();
    }

    void resetforroute(int optimalcost)
    {
        heat = 0;
        mistakes = 0;
        stars = 0;
        double value = ceil(1.5 * (double)optimalcost) + 2.0;
        heatlimit = (int)value;
        starttime = clock();
    }

    void resetforlevel()
    {
        heat = 0;
        mistakes = 0;
        stars = 0;
        heatlimit = 10;
        starttime = clock();
    }

    void addheat(int amount)
    {
        heat = heat + amount;
    }

    void addmistake()
    {
        mistakes = mistakes + 1;
        heat = heat + 2;
    }

    bool budgetover()
    {
        if (heatlimit > 0 && heat > heatlimit)
        {
            return true;
        }
        if (mistakes >= 5)
        {
            return true;
        }
        return false;
    }

    int calculatestars(bool valid)
    {
        if (!valid)
        {
            stars = 0;
            return stars;
        }
        if (mistakes == 0)
        {
            stars = 3;
        }
        else if (mistakes == 1)
        {
            stars = 2;
        }
        else
        {
            stars = 1;
        }
        return stars;
    }

    int getheat()
    {
        return heat;
    }

    int getheatlimit()
    {
        return heatlimit;
    }

    int getmistakes()
    {
        return mistakes;
    }

    int getstars()
    {
        return stars;
    }

    int elapsedseconds()
    {
        clock_t now = clock();
        double seconds = (double)(now - starttime) / (double)CLOCKS_PER_SEC;
        return (int)seconds;
    }
};

#endif
