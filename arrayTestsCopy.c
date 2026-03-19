#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

struct cards
{
    char name[16];
    int number;
};

void resizeArray(void **p)
{
    //printf("Success 1\n");
    (*p) = realloc((*p), (((int*) (*p))[0]*sizeof(struct cards) + 2*sizeof(struct cards))+4); //gives array 2 extra elements
    //printf("Success 2\n");

    ((int*) (*p))[0] += 2; //since 0 element is not used to store real data, the integer is being used as a counter instead of making an extra variable
    printf("Counter: %d\n",((int*) (*p))[0]);

    ((struct cards*)(*p))[((int*)(*p))[0]-2].number = 3;
    ((struct cards*)(*p))[((int*)(*p))[0]-1].number = 2;

    printf("Array slot %d: %d\nArray slot %d: %d\n",((int*)(*p))[0]-2, ((struct cards*)(*p))[((int*)(*p))[0]-2].number, ((int*)(*p))[0]-1, ((struct cards*)(*p))[((int*)(*p))[0]-1].number);
}

void main()
{
    void *arr = malloc(4);
    ((int*) arr)[0] = 1;
    
    resizeArray(&arr); //resize array from 1 to 3
    resizeArray(&arr); //resize array from 3 to 4
    resizeArray(&arr);
    resizeArray(&arr);
}