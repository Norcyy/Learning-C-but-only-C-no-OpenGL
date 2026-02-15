#include <stdio.h>
#include <string.h>

int main()
{

    int age = 0;
    float gpa = 0.0f;
    char grade = '\0';
    char name[30] = "";

    printf("Enter your age: ");
    scanf("%d", &age);

    printf("Enter your gpa: ");
    scanf("%f", &gpa);

    printf("Enter your grade: ");
    scanf(" %c", &grade); //space clears input buffer

    getchar(); // clears input buffer
    printf("Enter your full name: ");
    fgets(name, sizeof(name), stdin); //input for multiple words, string size, standard input
    name[strlen(name) - 1] = '\0'; // uses string header, strlen is string length and subtracts one character off the end which clears line

    printf("%s\n", name);
    printf("%d\n", age);
    printf("%f\n", gpa);
    printf("%c\n", grade);

    return 0;
}