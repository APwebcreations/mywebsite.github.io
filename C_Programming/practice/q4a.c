#include <stdio.h>
int main()
{
    char ch;
    int i = 0;
    char arr[5];
    do
    {
        scanf(" %c", &ch);
        if ((int)ch < 71 && (int)ch > 64 || (int)ch > 96 && (int)ch < 102)
        {
            arr[i] = ch;
            i++;
        }
        else
            printf("Invalid grade input \n");
    } while (i < 5);
    int ca = 0, cb = 0, cc = 0, cd = 0, ce = 0;
    for (int k = 0; k < 5; k++)
    {
        if (arr[k] == 'A' || arr[k] == 'a')
            ca++;
        else if (arr[k] == 'B' || arr[k] == 'b')
            cb++;
        else if (arr[k] == 'C' || arr[k] == 'c')
            cc++;
        else if (arr[k] == 'D' || arr[k] == 'd')
            cd++;
        else if (arr[k] == 'E' || arr[k] == 'e')
            ce++;
    }
    printf("A : %d, ", ca);
    printf("B : %d, ", cb);
    printf("C : %d, ", cc);
    printf("D : %d, ", cd);
    printf("E : %d", ce);
    return 0;
}