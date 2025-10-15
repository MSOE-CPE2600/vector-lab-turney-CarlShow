/*

    Carl Show
    main.c
    The driver designed to do the Lab 5 operation
    -   Design a program that can perform rudamentary vector calculator
    -   incorperate standard vector functions like addition, subtraction, scalar multiplication, and dot/cross products.
    October 1st, 2025

*/

#include <stdio.h>
#include <string.h>
#include "parser.h"

int main()
{
    vector arr[16] = {{"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0},
                      {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}, {"", 0, 0, 0, 0}}; 
    char in[40];
    printf("Welcome to vectlab! type \"-h\" for a list of commands!\n");
    while(1)
    {
        printf("vectlab > ");
        fgets(in, 40, stdin);
        printf("vectlab < ");
        vector* out = parse(in, arr);
        if(strcmp(out[0].name, "--ENDFLAG--") == 0)
        {
            printf("\nThank you for using vectlab!\n");
            break;
        }
        for(int i = 0; i < 16; i++)
        {
            //printf("%s, %lf, %lf, %lf\n", out[i].name, out[i].x, out[i].y, out[i].z);
            arr[i] = out[i];
        }
    }
    return 0;
}