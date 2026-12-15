#include <stdio.h>
int main()
{
    int a, b, c;
    printf("Enter a : ");
    scanf("%d", &a);
    printf("Enter b : ");
    scanf("%d", &b);
    printf("Enter c : ");
    scanf("%d", &c);
    if (a < b)
    {
        if (a < c)
        {
            if (b < c)
                printf("%d", b);
            else
                printf("%d", c);
        }
    }
    if (b < a)
    {
        if (b < c)
        {
            if (a < c)
                printf("%d", a);
            else
                printf("%d", c);
        }
    }
    if (c < b)
    {
        if (c < a)
        {
            if (b < a)
                printf("%d", b);
            else
                printf("%d", a);
        }
    }
    return 0;
}