#pragma once

#include <Arduino.h>
#include <Preferences.h>

int needleValue(int remaining, int budget);
void spend(int amount);
void startBudget();
void setBudget(int amount);
int getRemaining();
int getBudget();