#include <stdio.h>
int findEven(int m)
{
    printf("Enter the sequence \n");
    int seq[20];
    int l = 0;
    for (int i = 0; i < 20; i++)
    {
        scanf("%d", &seq[i]);
        if (seq[i] == -1)
            break;
        l++;
    }
    int c = 0, index = -1;
    for (int i = 0; i < l; i++)
    {
        if (seq[i] % 2 == 0)
        {
            c++;
        }
        if (c == m)
            return seq[i];
    }

    if (index == -1)
        return index;
}
int main()
{
    int m;
    printf("Enter the positive integer m : ");
    scanf("%d", &m);
    printf("output : %d\n", findEven(m));
    return 0;
}