#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[30];       /* N stored as text, one digit per character */
    long runSum = 0;  /* sum of all runs */
    long descSum = 0; /* sum of all descents */
    long cur;         /* value of the run being built */
    int i, n;

    printf("Enter N: ");
    scanf("%29s", s); /* %29s stops us overflowing the array */

    n = strlen(s);
    cur = s[0] - '0'; /* first digit starts the first run */

    for (i = 1; i < n; i++)
    {
        int prev = s[i - 1] - '0';
        int d = s[i] - '0';

        if (d > prev)
        {
            cur = cur * 10 + d; /* still increasing: extend run */
        }
        else
        {
            runSum += cur;            /* run ended, add it */
            descSum += prev * 10 + d; /* the two digits at the drop = descent */
            cur = d;                  /* new run starts at this digit */
        }
    }
    runSum += cur; /* last run has no descent after it */

    printf("%ld\n", runSum - descSum);
    return 0;
}