#include "budget.h"

static int budget = 100000;
static int remaining = 100000;
static Preferences prefs;

int needleValue(int remaining, int budget)
{
    if (remaining <= 0 || budget == 0)
    {
        return 0;
    }

    return double(remaining) / budget * 255;
}

void spend(int amount)
{
    remaining -= amount;
    prefs.putInt("remaining", remaining);
    dacWrite(25, needleValue(remaining, budget));
}

void startBudget()
{
    prefs.begin("budget", false);
    remaining = prefs.getInt("remaining", 100000);
    budget = prefs.getInt("budget", 100000);
    dacWrite(25, needleValue(remaining, budget));
}

void setBudget(int amount)
{
    remaining = amount;
    budget = amount;
    prefs.putInt("remaining", amount);
    prefs.putInt("budget", amount);
    dacWrite(25, needleValue(remaining, budget));
}

int getRemaining()
{
    return remaining;
}
int getBudget()
{
    return budget;
}