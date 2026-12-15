#include <stdio.h>
int vowels(char str[])
{
    char *ptr = str;
    int count = 0;
    while (*ptr != '\0')
    {
        if (*ptr == 'a' || *ptr == 'e' || *ptr == 'i' || *ptr == 'o' || *ptr == 'u' || *ptr == 'A' || *ptr == 'E' || *ptr == 'I' || *ptr == 'O' || *ptr == 'U')
            count++;
        ptr++;
    }
    return count;
}
int words(char str[])
{
    char *ptr = str;
    int count = 0;
    while (*ptr != '\0')
    {
        if (*ptr == ' ')
            count++;
        ptr++;
    }
    return count + 1;
}
void palindrome(char str[])
{
    int size, i, j;
    char *ptr = str;
    while (*ptr != '\0')
    {
        size++;
        ptr++;
    }
    char s[size];
    for (i = 0, j = size; i <= j; i++, j--)
        s[i] = str[j];
    if (s == str)
        printf("String is palindrome");
    else
        printf("String is not palindrome");
    return;
}
int main()
{
    char str[100];
    printf("Enter the string: ");
    scanf("%[^\n]s", str);
    printf("No of vowels is %d\n", vowels(str));
    printf("No of words is %d\n", words(str));
    palindrome(str);
    return 0;
}