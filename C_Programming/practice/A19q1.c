#include <stdio.h>
void cyclic(char str[], int e, int o)
{
    int l = 0;
    while (str[l] != '\0')
    {
        l++;
    }
    for (int i = 0; i < l; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            if (i % 2 != 0)
            {
                str[i] = (char)('A' + (str[i] - 'A' + o) % 26);
            }
            else
                str[i] = (char)('A' + (str[i] - 'A' + e) % 26);
        }
    }
    printf("%s", str);
}
int main()
{
    char str[100];
    printf("Enter the string : ");
    scanf("%[^\n]s", str);
    int k1, k2;
    printf("Enter k1 and k2");
    scanf("%d %d", &k1, &k2);
    cyclic(str, k1, k2);
    return 0;
}