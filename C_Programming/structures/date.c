#include <stdio.h>
int main()
{
    typedef struct Date
    {
        int date;
        int month;
        int year;
    } Date;
    Date a, b;
    a.date = 4;
    a.month = 12;
    a.year = 2006;
    b.date = 28;
    b.month = 7;
    b.year = 2007;
    int flag = 0;
    if (a.date == b.date)
        flag = 1;
    if (a.month == b.month)
        flag = 1;
    if (a.year == b.year)
        flag = 1;
    if (flag == 0)
        printf("The dates are different\n");
    else
        printf("The dates are same\n");
    return 0;
}