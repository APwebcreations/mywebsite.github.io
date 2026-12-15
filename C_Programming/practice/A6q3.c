#include <stdio.h>
int compact(int seq[], int l)
{
    if (l == 0)
        return 0;
    int nl = 1;
    for (int i = 1; i < l; i++)
    {
        if (seq[i] != seq[nl - 1])
        {
            seq[nl] = seq[i];
            nl++;
        }
    }
    return nl;
}
int main()
{
    printf("Enter the sequence (Enter -1 to stop) \n");
    int seq[20];
    int l = 0;
    for (int i = 0; i < 20; i++)
    {
        scanf("%d", &seq[i]);
        if (seq[i] == -1)
            break;
        l++;
    }
    int nl = compact(seq, l);
    printf("Length of the new array is : %d\n", nl);

    for (int i = 0; i < nl; i++)
        printf("%d ", seq[i]);
    return 0;
}