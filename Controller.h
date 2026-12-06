#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "GraphAlgorithms.h"
#include "Containers.h"

class Controller
{
private:
    int stepindex;
    int totalsteps;

public:
    Controller()
    {
        stepindex = 0;
        totalsteps = 0;
    }

    void reset(int total)
    {
        stepindex = 0;
        totalsteps = total;
    }

    bool stepforward()
    {
        if (stepindex < totalsteps)
        {
            stepindex = stepindex + 1;
            return true;
        }
        return false;
    }

    void runtoend()
    {
        stepindex = totalsteps;
    }

    bool finished()
    {
        return stepindex >= totalsteps;
    }

    int getstepindex()
    {
        return stepindex;
    }

    int gettotalsteps()
    {
        return totalsteps;
    }

    algostep currentstep(dynarray<algostep>& steps)
    {
        algostep empty;
        empty.node = -1;
        empty.from = -1;
        empty.to = -1;
        empty.value = 0;
        empty.text = "Press Step or Run to start.";
        if (stepindex <= 0)
        {
            return empty;
        }
        return steps.get(stepindex - 1);
    }
};

#endif
