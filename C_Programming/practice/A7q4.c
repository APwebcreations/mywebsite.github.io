#include <stdio.h>
typedef struct
{
    int hour;
    int minute;
    int second;
} time;
int main()
{
    time t1;
    time t2;
    time t3;
    printf("Enter time T1 : ");
    scanf("%d %d %d", &t1.hour, &t1.minute, &t1.second);
    printf("Enter time T2 : ");
    scanf("%d %d %d", &t2.hour, &t2.minute, &t2.second);
    t3.second = t1.second + t2.second;
    if (t3.second > 60)
    {
        t3.second = (t1.second + t2.second) % 60;
        t3.minute = (t1.second + t2.second) / 60 + t1.minute + t2.minute;
    }
    t3.minute = t1.minute + t2.minute;
    t3.hour = t1.hour + t2.hour;
    if (t3.minute > 60)
    {
        t3.minute = t3.minute % 60;
        t3.hour = t3.hour + 1;
    }

    printf("%d:%d:%d\n", t3.hour, t3.minute, t3.second);
    return 0;
}