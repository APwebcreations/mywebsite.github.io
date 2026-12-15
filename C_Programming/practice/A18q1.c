#include <stdio.h>
int main()
{
    for (int n = 1000; n < 15000; n++)
    {
        int c = 0;
        for (int i = 1; i * i * i < n; i++)
        {
            for (int j = i + 1; j * j * j < n; j++)
            {
                if (i * i * i + j * j * j == n)
                    c++;
            }
        }
        if (c == 2)
            printf("%d\n", n);
    }
    return 0;
}