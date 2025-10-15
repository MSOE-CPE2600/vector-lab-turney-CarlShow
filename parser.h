/*

    Carl Show
    parser.h
    October 1st, 2025

*/

typedef struct {
    char name[17];
    double x, y, z;
    short inUse;
} vector;

vector* parse(char* x, vector y[]);