#include <stdio.h>
#include <stdbool.h>

int main()
{
    //ints for whole numbers
    int age = 25;
    int year = 2026;
    int quantity = 12;

    //floats for decimals
    float price = 19.95;

    //doubles for precise numbers
    double pi = 3.14159265358979;

    //char for text - use single quotes
    char grade = 'A';

    //char [] for 'array of characters,' - use double quotes
    char name[] = "Norcy of Gotsen";

    //bool is true or false
    bool isOnline = false;

    //%d for data
    printf("You are %d years old\n", age);
    printf("The year is %d\n", year);
    printf("You have ordered %d x items\n", quantity);

    //%f for float
    printf("The individual price is %.2f\n", price);
    printf("The total price is %.2f\n", price*quantity);

    // %lf for long float, .15 for length of displayed float
    printf("The value of pi is %.15lf\n", pi);

    //%s for string, %c for character
    printf("%s's grade is %c\n", name, grade);

    printf("%d", isOnline);

    //%x.y x = min digits before decimal, y is max digits after decimal
    //%-x left aligns
    //%0x puts 0s ahead of blank digits
    //+x will write if number is positive
    

    return 0;
}