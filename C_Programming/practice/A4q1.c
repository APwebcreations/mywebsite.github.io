#include <stdio.h>
int main()
{
    int r = 0, p = 0, v = 0;
    int total;
    printf("Movie ticket booking system\n");
    printf("Regular seats priced at $10\nPremium seats priced at $15\nVIP seats priced at $20\n");
    switch (true)
    {
    case 1:
        printf("Regular : ");
        scanf("%d", &r);
    case 2:
        printf("Premium : ");
        scanf("%d", &p);
    case 3:
        printf("VIP : ");
        scanf("%d", &v);
    }
    total = r * 10 + p * 15 + v * 20;
    if (total > 50)
    {
        total *= 0.9;
    }
    printf("The total cost is : $%d\n", total);
    return 0;
}