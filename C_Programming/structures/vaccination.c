#include <stdio.h>
typedef struct vaccination
{
    char name[50];
    int pop;
    float vac;
} vaccination;
void read_input(vaccination city[])
{
    int i = 0;
    while (i < 10)
    {
        printf("Enter the name of the city: ");
        scanf("%s", city[i].name);
        printf("Enter the population of %s :", city[i].name);
        scanf("%d", &city[i].pop);
        printf("Enter the percentage of people vaccinnated in %s :", city[i].name);
        scanf("%f", &city[i].vac);
        i++;
    }
    return;
}
void display(vaccination city[])
{
    int i = 0;
    while (i < 10)
    {
        printf("%s\n", city[i].name);
        printf("Population of %s : %d\n", city[i].name, city[i].pop);
        printf("Percentage of people vaccinnated in %s : %f\n", city[i].name, city[i].vac);
        i++;
    }
    return;
}
void find(vaccination city[])
{
    int j = 0;
    while (j < 10)
    {
        for (int i = 0; i < 9 - j; i++)
        {
            vaccination v;
            if (city[i].vac < city[i + 1].vac)
            {
                v = city[i];
                city[i] = city[i + 1];
                city[i + 1] = v;
            }
        }
        j++;
    }
    for (int i = 0; i < 3; i++)
        printf("%s\n", city[i].name);
    return;
}
int main()
{
    vaccination city[10];
    read_input(city);
    display(city);
    find(city);
    return 0;
}