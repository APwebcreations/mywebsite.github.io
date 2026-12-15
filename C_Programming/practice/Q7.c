#include <stdio.h>
#include <string.h>
void reverse(char str[])
{
    int len = strlen(str);
    char s[len];
    for (int i = 0; i < len; i++)
    {
        s[i] = str[len - 1 - i];
    }
    printf("The original string : %s\n", str);
    printf("The reversed string : %s\n", s);
    return;
}
int vowel(char str[])
{
    int count = 0;
    int l = strlen(str);
    for (int i = 0; i < l; i++)
    {
        if (str[i] == 'A' || str[i] == 'a' || str[i] == 'E' || str[i] == 'e' || str[i] == 'I' || str[i] == 'i' || str[i] == 'O' || str[i] == 'o' || str[i] == 'U' || str[i] == 'u')
            count++;
    }
    return count;
}
int main()
{
    char str[100];
    printf("Enter the string : ");
    scanf("%[^\n]s", str);
    reverse(str);
    printf("The total number of vowels : %d\n", vowel(str));
    return 0;
}