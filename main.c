/*

    Carl Show
    main.c
    The driver designed to do the Lab 7 operation
    -   Design a program that can perform rudamentary vector calculator
    -   Have a dynamicly incorperated
    October 1st, 2025

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "parser.h"
#include "vector.h"
#include "linkedList.h"

int main()
{
    linkNode* root = (linkNode*)malloc(sizeof(linkNode));
    char in[40];
    int inLoop = 1;
    printf("Welcome to vectlab! type \"-h\" for a list of commands!\n");
    while(inLoop)
    {
        printf("vectlab > ");
        fgets(in, 40, stdin);
        printf("vectlab < ");
        int out = parse(in, root);
        switch(out)
        {
            case -1:
            printf("\nThank you for using vectlab!\n");
            inLoop = 0;
            break;
        }
    }
    return 0;
}