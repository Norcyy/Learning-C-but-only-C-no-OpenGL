#include <stdio.h>
#include <string.h>
#include <stdbool.h>

struct character
{
    char name[50];
    int age;
};

void updateStruct(struct character *p, char setName[], int setAge)
{
    strcpy(p->name,setName);
    p->age = setAge;
}

int main()
{
    struct character Norcy;
    updateStruct(&Norcy, "Norcy", 19);
    printf("Character name: %s \nCharacter age: %d",Norcy.name, Norcy.age);
}