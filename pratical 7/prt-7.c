#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

char stack[MAX], temp[10];
int top = -1;

/* FUNCTION DECLARATIONS */
void push(char *, int *, char);
char pop(char *, int *);
char stacktop(char *);
void printt(char *, int *, char[], int);
void error();
int ister(char);
int isnter(char);
int isstate(char);
void isproduct(char, char);
void isreduce(char, char);

/* TERMINALS & NON-TERMINALS */
char ter[6] = {'i','+','*','(',')','$'};
char nter[3] = {'E','T','F'};
char states[12] = {'a','b','c','d','e','f','g','h','i','j','k','l'};

/* ACTION TABLE */
struct action {
    char row[6][10];
} A[12] = {
    {{"s5","","","","",""}},
    {{"","s6","","","","acc"}},
    {{"","r2","s7","","r2","r2"}},
    {{"","r4","r4","","r4","r4"}},
    {{"s5","","","","",""}},
    {{"","r6","r6","","r6","r6"}},
    {{"s5","","","","",""}},
    {{"s5","","","","",""}},
    {{"","s6","","","s11",""}},
    {{"","r1","s7","","r1","r1"}},
    {{"","r3","r3","","r3","r3"}},
    {{"","r5","r5","","r5","r5"}}
};

/* GOTO TABLE */
struct gotol {
    char r[3][10];
} G[12] = {
    {{"b","c","d"}},
    {{"","",""}},
    {{"","",""}},
    {{"","",""}},
    {{"h","c","d"}},
    {{"","",""}},
    {{"","i","d"}},
    {{"","","j"}},
    {{"","",""}},
    {{"","",""}},
    {{"","",""}},
    {{"","",""}}
};

/* GRAMMAR RULES */
struct grammar {
    char left;
    char right[10];
};

struct grammar rl[6] = {
    {'E',"E+T"},
    {'E',"T"},
    {'T',"T*F"},
    {'T',"F"},
    {'F',"(E)"},
    {'F',"i"}
};

int main()
{
    char inp[80], x, p, dl[10], y;
    int i = 0, j, k, l, m, n;

    printf("Enter input (end with $): ");
    scanf("%s", inp);

    push(stack, &top, 'a');  // initial state

    printf("\nSTACK\t\tINPUT\n");
    printt(stack, &top, inp, i);

    do {
        x = inp[i];
        p = stacktop(stack);

        isproduct(x, p);

        if(strcmp(temp,"emp")==0)
            error();

        else if(strcmp(temp,"acc")==0)
            break;

        else if(temp[0]=='s')   // SHIFT
        {
            push(stack, &top, inp[i]);
            push(stack, &top, temp[1]);
            i++;
        }

        else if(temp[0]=='r')   // REDUCE
        {
            j = temp[1] - '0';

            strcpy(temp, rl[j-1].right);
            n = strlen(temp);

            for(k = 0; k < 2*n; k++)
                pop(stack, &top);

            dl[0] = rl[j-1].left;
            dl[1] = '\0';

            push(stack, &top, dl[0]);

            l = top;
            y = stack[l-1];

            isreduce(y, dl[0]);

            for(m = 0; temp[m] != '\0'; m++)
                push(stack, &top, temp[m]);
        }

        printt(stack, &top, inp, i);

    } while(inp[i] != '\0');

    if(strcmp(temp,"acc")==0)
        printf("\nAccepted\n");
    else
        printf("\nNot Accepted\n");

    return 0;
}

/* FUNCTIONS */

void push(char *s, int *sp, char item)
{
    if(*sp >= MAX-1)
        printf("Stack Full\n");
    else
        s[++(*sp)] = item;
}

char pop(char *s, int *sp)
{
    if(*sp < 0)
    {
        printf("Stack Empty\n");
        return '\0';
    }
    return s[(*sp)--];
}

char stacktop(char *s)
{
    return s[top];
}

void error()
{
    printf("\nError in input\n");
    exit(0);
}

int ister(char x)
{
    for(int i=0;i<6;i++)
        if(x==ter[i]) return i;
    return -1;
}

int isnter(char x)
{
    for(int i=0;i<3;i++)
        if(x==nter[i]) return i;
    return -1;
}

int isstate(char p)
{
    for(int i=0;i<12;i++)
        if(p==states[i]) return i;
    return -1;
}

void isproduct(char x, char p)
{
    int i = isstate(p);
    int j = ister(x);

    if(i == -1 || j == -1)
        strcpy(temp,"emp");
    else
        strcpy(temp, A[i].row[j]);
}

void isreduce(char x, char p)
{
    int i = isstate(x);
    int j = isnter(p);

    if(i == -1 || j == -1)
        strcpy(temp,"emp");
    else
        strcpy(temp, G[i].r[j]);
}

void printt(char *t, int *p, char inp[], int i)
{
    printf("\n");

    for(int r=0;r<=*p;r++)
        printf("%c", t[r]);

    printf("\t\t");

    for(int r=i;inp[r]!='\0';r++)
        printf("%c", inp[r]);
}