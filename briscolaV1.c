#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

struct cards
{
    char name[24];
    int order;
    int value;
    char suit[12];
    bool briscola;
    bool played;
};

void initialise(struct cards *p);
void updateStruct(struct cards *p, struct cards *k);
void sortCards();
bool charCheck(char i[],char m[]);

int main()
{
    srand(time(NULL));
    int cardsRemaining;
    int random;
    struct cards temp;
    struct cards bottomCard;
    struct cards cards[40];

    initialise(cards);

    random = rand() % 40;
    cards[random].briscola = true;
    updateStruct(&bottomCard, &cards[random]);
    updateStruct(&cards[random], &cards[39]);
    updateStruct(&cards[39], &bottomCard);

    for(int n=0;n<=38;n++)
    {
        if (charCheck(cards[n].suit, cards[39].suit))
        {
            cards[n].briscola = true;
        }
    }
    printf("The briscola is %s\n", cards[39].suit);
    for (int n=0;n<=39;n++)
    {
        printf("%s\n%d\n", cards[n].name, cards[n].briscola);
    }

    return 0;
}

void updateStruct(struct cards *p, struct cards *k)
{
    strcpy(p->name,k->name);
    p->order = k->order;
    p->value = k->value;
    strcpy(p->suit,k->suit);
    p->briscola = k->briscola;
    p->played = k->played;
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

void initialise(struct cards *p)
{
    struct cards k[40] =
    {
        {
            "Ace of Denari",
            10,
            11,
            "denari",
            false,
            false
        },
        {
            "2 of Denari",
            2,
            0,
            "denari",
            false,
            false
        },
        {
            "3 of Denari",
            9,
            10,
            "Denari",
            false,
            false
        },
        {
            "4 of Denari",
            2,
            0,
            "Denari",
            false,
            false
        },
        {
            "5 of Denari",
            3,
            0,
            "Denari",
            false,
            false
        },
        {
            "6 of Denari",
            4,
            0,
            "Denari",
            false,
            false
        },
        {
            "7 of Denari",
            5,
            0,
            "Denari",
            false,
            false
        },
        {
            "Knave of Denari",
            6,
            2,
            "Denari",
            false,
            false
        },
        {
            "Knight of Denari",
            7,
            3,
            "Denari",
            false,
            false
        },
        {
            "King of Denari",
            8,
            4,
            "Denari",
            false,
            false
        },
        {
            "Ace of Cups",
            10,
            11,
            "Cups",
            false,
            false
        },
        {
            "2 of Cups",
            1,
            0,
            "Cups",
            false,
            false
        },
        {
            "3 of Cups",
            9,
            10,
            "Cups",
            false,
            false
        },
        {
            "4 of Cups",
            2,
            0,
            "Cups",
            false,
            false
        },
        {
            "5 of Cups",
            3,
            0,
            "Cups",
            false,
            false
        },
        {
            "6 of Cups",
            4,
            0,
            "Cups",
            false,
            false
        },
        {
            "7 of Cups",
            5,
            0,
            "Cups",
            false,
            false
        },
        {
            "Knave of Cups",
            6,
            2,
            "Cups",
            false,
            false
        },
        {
            "Knight of Cups",
            7,
            3,
            "Cups",
            false,
            false
        },
        {
            "King of Cups",
            8,
            4,
            "Cups",
            false,
            false
        },
        {
            "Ace of Swords",
            10,
            11,
            "Swords",
            false,
            false
        },
        {
            "2 of Swords",
            1,
            0,
            "Swords",
            false,
            false
        },
        {
            "3 of Swords",
            9,
            10,
            "Swords",
            false,
            false
        },
        {
            "4 of Swords",
            2,
            0,
            "Swords",
            false,
            false
        },
        {
            "5 of Swords",
            3,
            0,
            "Swords",
            false,
            false
        },
        {
            "6 of Swords",
            4,
            0,
            "Swords",
            false,
            false
        },
        {
            "7 of Swords",
            5,
            0,
            "Swords",
            false,
            false
        },
        {
            "Knave of Swords",
            6,
            2,
            "Swords",
            false,
            false
        },
        {
            "Knight of Swords",
            7,
            3,
            "Swords",
            false,
            false
        },
        {
            "King of Swords",
            8,
            4,
            "Swords",
            false,
            false
        },
        {
            "Ace of Clubs",
            10,
            11,
            "Clubs",
            false,
            false
        },
        {
            "2 of Clubs",
            1,
            0,
            "Clubs",
            false,
            false
        },
        {
            "3 of Clubs",
            9,
            10,
            "Clubs",
            false,
            false
        },
        {
            "4 of Clubs",
            2,
            0,
            "Clubs",
            false,
            false
        },
        {
            "5 of Clubs",
            3,
            0,
            "Cups",
            false,
            false
        },
        {
            "6 of Clubs",
            4,
            0,
            "Clubs",
            false,
            false
        },
        {
            "7 of Clubs",
            5,
            0,
            "Clubs",
            false,
            false
        },
        {
            "Knave of Clubs",
            6,
            2,
            "Clubs",
            false,
            false
        },
        {
            "Knight of Clubs",
            7,
            3,
            "Clubs",
            false,
            false
        },
        {
            "King of Clubs",
            8,
            4,
            "Clubs",
            false,
            false
        }
    };

    for(int n=0;n<=39;n++)
    {
        updateStruct(&p[n], &k[n]);
    }
}