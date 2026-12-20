#include "validation.h"

bool validInput(String data)
{
    if (data.length() == 0)
    {
        return 0;
    }
    int p = 1;
    double num = 0;
    int intg = 1;
    for (int i = 0; i < data.length() && intg == 1; i++)
    {
        if (data[i] >= '0' && data[i] <= '9')
        {
            num = num + (data[i] * p);
            p *= 10;
        }
        else if ((data[i] == ',' || data[i] == '.') && num != 0)
        {
            intg = -(++i);
        }
        else
        {
            return 0;
        }
    }
    if (intg < 0)
    {
        p = 0.1;
        for (int i = -intg; i < data.length(); i++)
        {
            if (data[i] >= '0' && data[i] <= '9')
            {
                num = num + (data[i] * p);
                p /= 10;
            }
            else
            {
                return 0;
            }
        }
    }
    return 1;
}