#include <stdio.h>
#include <string.h>
#include <stdbool.h>

bool charCheck(char i[],char m[]); //function for comparing two strings

int main()
{
    char userInput[50] = "";

    printf("how do you spell fish?\n");
    fgets(userInput,sizeof(userInput),stdin);
    userInput[strlen(userInput)-1] = '\0';

    if(charCheck(userInput, "fish"))
    {
        printf("correct\n");
    }
    else
    {
        printf("incorrect\n");
    }

    return 0;
}

bool charCheck(char i[],char m[])
{
    for (int n=0; n<strlen(i); n++)
    {
        if(i[n] != m[n])
        {
            return false;
        }
    }
    return true;
}