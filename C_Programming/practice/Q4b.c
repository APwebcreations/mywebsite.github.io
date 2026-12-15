#include <stdio.h>
int binary(int s)
{
    int i = 0;
    int temp = 0;
    while (s > 0)
    {
        temp = temp * 10 + s % 2;
        s /= 2;
        i++;
    }
    int bin = 0;
    while (temp > 0)
    {
        bin = bin * 10 + temp % 10;
        temp /= 10;
    }
    return bin;
}
int main()
{
    int m1, m2, m3, m4;
    printf("Enter the marks of the four subjects : ");
    scanf("%d %d %d %d", &m1, &m2, &m3, &m4);
    int S = m1 + m2 + m3 + m4;
    printf("%d in binary form is : %d\n", S, binary(S));
    return 0;
}