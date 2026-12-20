#include "validation.h"

bool validInput(String data)
{
    if (data.length() == 0)
    {
        return 0;
    }
    int intg = 1;
    for (int i = 0; i < data.length() && intg == 1; i++)
    {
        if ((data[i] == ',' || data[i] == '.') && i > 0)
        {
            intg = -(++i);
        }
        else if (!(data[i] >= '0' && data[i] <= '9'))
        {
            return 0;
        }
    }
    if (intg < 0)
    {
        for (int i = -intg; i < data.length(); i++)
        {
            if (!(data[i] >= '0' && data[i] <= '9'))
            {
                return 0;
            }
        }
    }
    return 1;
}