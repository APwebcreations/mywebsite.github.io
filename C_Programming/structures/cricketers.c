#include <stdio.h>
int main()
{
    typedef struct cricketers
    {
        char name[50];
        int age;
        int matches;
        float avg;
    } cricketers;
    cricketers arr[20];
    for (int i = 0; i < 3; i++)
    {
        printf("Enter cricketer %d name, age, num of test matches and avg score\n", i + 1);
        scanf("%s", arr[i].name);
        scanf("%d", &arr[i].age);
        scanf("%d", &arr[i].matches);
        scanf("%f", &arr[i].avg);
        printf("\n");
    }
    for (int i = 0; i < 3; i++)
    {
        printf("Name : %s \n", arr[i].name);
        printf("Age : %d \n", arr[i].age);
        printf("Matches : %d \n", arr[i].matches);
        printf("Average : %f \n\n", arr[i].avg);
    }
    return 0;
}