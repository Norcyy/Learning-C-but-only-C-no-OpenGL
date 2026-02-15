#include <stdio.h>
#include <string.h>
#include <stdbool.h>

char userInput[50] = "";
char answerOne[50] = "true";
char answerTwo[50] = "false";

int main()
{
    bool rayIsABum = true;

    printf("Is ray a bum, true or false\n");
    fgets(userInput,sizeof(userInput),stdin);
    //printf("%d \n",strlen(userInput));

    for (int n = 0 ; n < (strlen(userInput) - 1); n++)
    {
        if(userInput[n] == answerOne[n])
        {
            rayIsABum = true;
            //printf("%c %d \n",userInput[n],rayIsABum);
        }
        else if (userInput[n] == answerTwo[n])
        {
            rayIsABum = false;
            //printf("%c %c %d \n",userInput[n], answerOne[n], rayIsABum);
            break;
        }
    }

    //rayIsABum = charCheck();

    if(rayIsABum)
    {
        printf("Ray is a bum\n");
    }
    else
    {
        printf("You're lying, ray is a bum\n");
    }
}

// bool charCheck()
// {
//     for (int n = 0 ; n < (strlen(userInput) - 1); n++)
//     {
//         if(userInput[n] != answerOne[n])
//         {
//             return false;
//             //printf("%c %d \n",userInput[n],rayIsABum);
//         }
//     }
//     return true;
// }