#include <stdio.h>
// char *consdup(char str[], int i)
// {
//     char *ptr = str;
//     if (*(ptr + i) == '\0')
//         return str;
//     if (*ptr == *(ptr + 1))
//     {
//         while (*ptr != '\0')
//         {
//             *(ptr + i + 1) = *(ptr + i + 2);
//             ptr++;
//         }
//     }
//     else
//     {
//         i++;
//         while (*ptr != '\0')
//         {
//             *(ptr + i) = *(ptr + i + 1);
//             ptr++;
//         }
//     }
//     return consdup(str, i);
char *consdup(char *str)
{
    char *ptr = str;

    if (*ptr == '\0')
        return str;

    if (*ptr == *(ptr + 1))
    {
        while (*ptr != '\0')
        {
            *ptr = *(ptr + 1);
            ptr++;
        }

        return consdup(str);
    }

    consdup(ptr + 1);
    return str;
}
int main()
{
    char str[50];
    printf("Enter the string:");
    scanf("%[^\n]s", str);
    printf("%s\n", consdup(str));
    return 0;
}