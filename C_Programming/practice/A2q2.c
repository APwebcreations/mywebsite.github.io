#include <stdio.h>
void encryption(char *mess, int key)
{
    if (*mess == '\0')
        return;
    if (*mess >= 'A' && *mess <= 'Z')
    {
        *mess = (char)('A' + (*mess - 'A' + key) % 26);
    }
    else if (*mess >= 'a' && *mess <= 'z')
    {
        *mess = (char)('a' + (*mess - 'a' + key) % 26);
    }
    encryption(mess + 1, key);
}
int main()
{
    char mess[100];
    int key;
    printf("Enter the message : ");
    scanf("%99[^\n]", mess);
    printf("Enter the key : ");
    scanf("%d", &key);
    encryption(mess, key);
    printf("%s", mess);
    return 0;
}