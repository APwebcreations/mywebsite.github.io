#include <stdio.h>
int Meraki_no(char num[])
{
    int l = 0;
    while (num[l] != '\0')
        l++;
    if (l == 1)
        return 1;
    return 1;
    int i = 0;
    int flag = 1;
    while (num[i + 1] != '\0')
    {
        int diff = (int)(num[i + 1]) - (int)(num[i]);
        if (diff != 1 || diff != -1)
            flag = 0;
    }
    if (flag == 1)
        return 1;
    else
        return 0;
}
int main()
{
    char num[10];
    printf("Enter the number : ");
    scanf("%s", num);
    if (Meraki_no(num))
        printf("yes\n");
    else
        printf("No\n");
    return 0;
}