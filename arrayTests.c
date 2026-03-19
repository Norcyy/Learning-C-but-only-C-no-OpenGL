#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#define print printf

typedef struct cards
{
    char name[16];
    int number;
} cards;

void resizeArray(cards **p, int *k)
{
    (*p) = realloc((*p), (*k + 2)*sizeof(cards)); //gives array 2 extra elements

    *k += 2; //since 0 element is not used to store real data, the integer is being used as a counter instead of making an extra variable
    print("Counter: %d\n",*k);

    (*p)[*k-2].number = 3;
    (*p)[*k-1].number = 2;

    print("Array slot %d: %d\nArray slot %d: %d\n",*k-2, (*p)[*k-2].number, *k-1, (*p)[*k-1].number);
}

void main()
{

    cards *arr = NULL;
    int counter = 0;

    //arr[0].number = 0;
    
    resizeArray(&arr, &counter); //resize array from 1 to 3
    resizeArray(&arr, &counter); //resize array from 3 to 4
    resizeArray(&arr, &counter);
    resizeArray(&arr, &counter);
}