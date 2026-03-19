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

//functions
void initialise(struct cards *p);
void updateStruct(struct cards *p, struct cards *k);
void sortCards(struct cards *p);
bool charCheck(char i[],char m[]);
void setStartHands(struct cards *p, struct cards *k, int c);
void compareCards(struct cards *t, int *pf, void **pos, void **pts);

int main()
{
    //random seed
    srand(time(NULL));

    //variables
    int random;
    int cardsRemaining = 40;
    int playFirst = 1;
    struct cards temp;
    struct cards bottomCard;
    struct cards cards[40];
    struct cards playerOneHand[3];
    struct cards playerTwoHand[3];
    struct cards table[2];
    void *playerOneStash = malloc(4);
    void *playerTwoStash = malloc(4);
    ((int*) playerOneStash)[0] = 1;
    ((int*) playerTwoStash)[0] = 1;

    initialise(cards);

    //Choosing bottom card
    random = (rand() % cardsRemaining) - 1;
    cards[random].briscola = true;
    updateStruct(&bottomCard, &cards[random]);
    updateStruct(&cards[random], &cards[39]);
    updateStruct(&cards[39], &bottomCard);

    //Setting briscola
    for(int n=0;n<=38;n++)
    {
        if (charCheck(cards[n].suit, cards[39].suit))
        {
            cards[n].briscola = true;
        }
    }

    //setting the starting hands
    setStartHands(playerOneHand, cards, cardsRemaining);
    setStartHands(playerTwoHand, cards, cardsRemaining);

    //BEGIN GAME
    updateStruct(&table[0], &playerOneHand[0]);
    updateStruct(&table[1], &playerTwoHand[0]);

    printf("PLAY 1\n%s\n%d\n\n",table[0].name,table[0].briscola);
    printf("PLAY 2\n%s\n%d\n\n",table[1].name,table[1].briscola);

    compareCards(table, &playFirst, &playerOneStash, &playerTwoStash);

    printf("\n\nNext round player start:\n%d\n\n",playFirst);
    printf("PLAYER ONE STASH\n");
    printf("%s\n",((struct cards*)(playerOneStash))[((int*)(playerOneStash))[0]-2].name);
    printf("%s\n\n",((struct cards*)(playerOneStash))[((int*)(playerOneStash))[0]-1].name);

    printf("PLAYER TWO STASH\n");
    printf("%s\n",((struct cards*)(playerTwoStash))[((int*)(playerTwoStash))[0]-2].name);
    printf("%s\n",((struct cards*)(playerTwoStash))[((int*)(playerTwoStash))[0]-1].name);
    

    return 0;
}

void compareCards(struct cards *t, int *pf, void **pos, void **pts)
{
    if (*pf == 1)
    {
        if (t[1].briscola)
        {
            if (t[0].briscola)
            {
                if (t[1].order > t[0].order)
                {
                    printf("Player 2 takes CASE 1");
                    *pf = 2;
                }
                else
                {
                    printf("Player 1 takes CASE 2");
                    *pf = 1;
                }
            }
            else
            {
                printf("Player 2 takes CASE 3");
                *pf = 2;
            }
        }
        else if ((charCheck(t[1].suit,t[0].suit)) && (t[1].order > t[0].order) && !(t[0].briscola))
        {
            printf("Player 2 takes CASE 4");
            *pf = 2;
        }
        else
        {
            printf("Player 1 takes CASE 5");
            *pf = 1;
        }
    }
    else
    {
        if (*pf == 1)
        {
            if (t[0].briscola)
            {
                if (t[1].briscola)
                {
                    if (t[0].order > t[1].order)
                    {
                        printf("Player 2 takes CASE 1");
                        *pf = 2;
                    }
                    else
                    {
                        printf("Player 1 takes CASE 2");
                        *pf = 1;
                    }
                }
                else
                {
                    printf("Player 2 takes CASE 3");
                    *pf = 2;
                }
            }
            else if ((charCheck(t[0].suit,t[1].suit)) && (t[0].order > t[1].order) && !(t[1].briscola))
            {
                printf("Player 2 takes CASE 4");
                *pf = 2;
            }
            else
            {
                printf("Player 1 takes CASE 5");
                *pf = 1;
            }
        }
    }

    if (*pf == 1)
    {
        (*pos) = realloc((*pos), (((int*) (*pos))[0]*sizeof(struct cards) + 2*sizeof(struct cards))+4); //add space for 2 cards + counter

        ((int*)(*pos))[0] += 2; //counter +2

        updateStruct(&((struct cards*)(*pos))[((int*)(*pos))[0]-2], &t[0]); //add table card 1
        updateStruct(&((struct cards*)(*pos))[((int*)(*pos))[0]-1], &t[1]); //add table card 2
    }
    else if (*pf == 2)
    {
        (*pts) = realloc((*pts), (((int*) (*pts))[0]*sizeof(struct cards) + 2*sizeof(struct cards))+4); //add space for 2 cards + counter

        ((int*)(*pts))[0] += 2; //counter +2

        updateStruct(&((struct cards*)(*pts))[((int*)(*pts))[0]-2], &t[0]); //add table card 1
        updateStruct(&((struct cards*)(*pts))[((int*)(*pts))[0]-1], &t[1]); //add table card 2
    }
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

void sortCards(struct cards *p)
{
    bool ok = false;
    struct cards temp;
    while (!ok)
    {
        ok = true;
        for(int n=1;n<=39;n++)
        {
            if (p[n-1].played)
            {
                updateStruct(&temp, &p[n]);
                updateStruct(&p[n], &p[n-1]);
                updateStruct(&p[n-1], &temp);
            }
        }
    }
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

void setStartHands(struct cards *p, struct cards *k, int c)
{
    int random;
    for(int n=0;n<=2;n++)
    {
        random = (rand() % (c-1)) - 1;
        k[random].played = true;
        updateStruct(&p[n], &k[random]);
        sortCards(*&k);
        c--;
    }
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