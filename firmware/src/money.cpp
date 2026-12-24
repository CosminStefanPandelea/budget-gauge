

#include "money.h"

int toBani(String data)
{
    int num = 0;
    bool integ = 1;
    int cnt = 0;
    for (int i = 0; i < data.length() && cnt < 2; i++)
    {
        if (data[i] >= '0' && data[i] <= '9')
        {
            num = num * 10 + (data[i] - '0');
            if (integ == 0)
            {
                cnt++;
            }
        }
        else if (data[i] == '.' || data[i] == ',')
        {
            integ = 0;
        }
    }
    while (cnt < 2)
    {
        num *= 10;
        cnt++;
    }
    return num;
}

String toLei(int bani)
{
    bool negativ = 0;
    if (bani < 0)
    {
        bani = -bani;
        negativ = true;
    }

    int lei = bani / 100;
    int rest = bani % 100;
    String text = String(lei) + ",";

    if (rest < 10)
    {
        text += "0";
    }

    text += String(rest);

    if (negativ)
    {
        text = "-" + text;
    }

    return text;
}