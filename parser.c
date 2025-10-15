/*

    Carl Show
    parser.c
    A helper script designed to parse input from main.
    October 1st, 2025

    This file is a bit of a doozy to navigate, keep tabs on where you are!

*/

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Redefine struct, as the code fails without this.
typedef struct {
    char name[17];
    double x, y, z;
    int inUse;
} vector;

#define ARRAY_SIZE 16

// Define functions
int find(char* name, vector array[ARRAY_SIZE]);
int assign(vector* vect, char* name, double x, double y, double z);
int allocate(char* name, vector array[ARRAY_SIZE], double x, double y, double z);
int simpleAllocate(char* name, vector array[ARRAY_SIZE], double x, double y, double z);
int add(vector* mod, vector a, vector b);
int subtract(vector* mod, vector a, vector b);
int mult(vector* mod, vector a, double b);
int dotProd(vector a, vector b);
int crossProd(vector* mod, vector a, vector b);

vector* parse(char* input, vector array[ARRAY_SIZE])
{
    // Make sure users don't name their vectors something they might not be able to access, also prevent using special reserved flags.
    int mod = 1;
    // Our token array maker
    char* tokenize[10]; // For some reason, it just works no matter how small or large the array is-- just make sure this number includes all targeted values
    tokenize[0] = strtok(input, ", ");
    int numTokens = 0;
    for(int i = 1; tokenize[i-1] != NULL || i < 9; i++)
    {
        char* tempToken = strtok(NULL, ", ");
        if(tempToken == NULL)
        {
            break;
        }
        tokenize[i] = tempToken;
        numTokens++; // Make sure you know how big the array is, too!
    }
    tokenize[numTokens][strlen(tokenize[numTokens]) - 1] = '\0'; // Remove the final character from the input, '\n'
    // This part is due to scanf collecting the "vectlab >" part of the input; no thanks for that! >:(
    if(numTokens == 0)
    {
        mod = 0;
        // Build a list.
        if(strcmp(tokenize[0], "list") == 0)
        {
            printf("\n");
            for(int i = 0; i < ARRAY_SIZE; i++)
            {
                // Check if each vector is in use
                if(array[i].inUse != 0)
                {
                    printf("%-12s, %12lf, %12lf, %12lf\n", array[i].name, array[i].x, array[i].y, array[i].z);
                }
                else
                {
                    // Illustrate any empty vectors
                    printf("-UNASSIGNED-,            -,            -,            -\n");
                }
            }
        }
        // Empty the array
        else if(strcmp(tokenize[0], "clear") == 0)
        {
            for(int i = 0; i < ARRAY_SIZE; i++)
            {
                // Turns out, all you need to do is make sure garbage collection takes place
                array[i].inUse = 0;
            }
            printf("Vector array cleaned!\n");
        }
        // Quit by sending the special --ENDFLAG-- back to main
        else if(strcmp(tokenize[0], "quit") == 0)
        {
            strcpy(array[0].name, "--ENDFLAG--");
        }
        // See if they input the help flag
        else if(strcmp(tokenize[0], "-h") == 0)
        {
            printf("\n\
>> Functions\n\
\t> list: Prints a list of all defined vectors\n\
\t> clear: Clears all defined vectors, giving a clean slate to work with\n\
\t> quit: Quits vectlab\n\
\n\
>> Format\n\
\t> a = 1 2 3\n\
\t\t> Defines a vector of the given lengths\n\
\t> a = b + c\n\
\t\t> Does an operation between 2 vectors and stores it;\n\
\t\tsupported operations are addition, subtraction, and scalar multiplication (one vector only)\n");
        }
        // Otherwise, assume the user is looking to display a stored vector
        else
        {
            int i = find(tokenize[0], array);
            if(i > -1)
            {
                printf("Vector %s is %f, %f, %f\n", array[i].name, array[i].x, array[i].y, array[i].z);
            }
            else
            {
                printf("No vector with that name has been found; try \"list\" to check the whole array.\n");
            }
        }
    }
    // Assignment, sets the next clear value in the vector array to the following result
    else if(strcmp(tokenize[1], "=") == 0)
    {
        mod = 0;
        vector tempVect = {"", 0, 0, 0, 1};
        int temp1 = find(tokenize[2], array);
        int temp2 = find(tokenize[4], array);
        vector target1, target2;
        if (temp1 > -1 && temp2 > -1)
        {
            switch(tokenize[3][0])
            {
                case '+': // Assignment addition
                    target1 = array[temp1];
                    target2 = array[temp2];
                    add(&tempVect, target1, target2);
                    simpleAllocate(tokenize[0], array, tempVect.x, tempVect.y, tempVect.z);
                break;
                case '-': // Assignment subtraction
                    target1 = array[temp1];
                    target2 = array[temp2];
                    subtract(&tempVect, target1, target2);
                    simpleAllocate(tokenize[0], array, tempVect.x, tempVect.y, tempVect.z);
                break;
                case '*': // Assignment dot product -- can't work, given that dot product returns a scalar!
                    printf("Dot products return a scalar value, and as such cannot be assigned; try again without assignment\n");
                break;
                case 'x': // Assignment cross product
                    target1 = array[temp1];
                    target2 = array[temp2];
                    crossProd(&tempVect, target1, target2);
                    simpleAllocate(tokenize[0], array, tempVect.x, tempVect.y, tempVect.z);
                break;
            }
        }
        else
        {
            // See if we might be dealing with a scalar multiplication
            if(tokenize[3][0] == '*') // Assignment scalar mult?
            {
                double potential1 = strtod(tokenize[2], NULL);
                double potential2 = strtod(tokenize[4], NULL);
                if(((int)potential1&(int)potential2) == 0) // See if at *one* of our potentials is a number
                {
                    if(potential2 == 0)
                    {
                        target1 = array[temp2];
                        mult(&tempVect, target1, potential1);
                        simpleAllocate(tokenize[0], array, tempVect.x, tempVect.y, tempVect.z);
                    }
                    else
                    {
                        target1 = array[temp1];
                        mult(&tempVect, target1, potential2);
                        simpleAllocate(tokenize[0], array, tempVect.x, tempVect.y, tempVect.z);
                    }
                }
                else // Decimal multiplication, report.
                {
                    printf("Scalar multiplication requires a vector and a decimal number, please try again.\n");
                }
            }
            else // Definitely assignment
            {
                double in1 = strtod(tokenize[2], NULL);
                double in2 = strtod(tokenize[3], NULL);
                double in3 = strtod(tokenize[4], NULL);
                simpleAllocate(tokenize[0], array, in1, in2, in3);
            }
        }
    }
    else
    {
        vector tempVect = {"", 0, 0, 0, 1};
        int temp1, temp2;
        vector target1, target2;
        // Calculation, simply print the result
        switch(tokenize[1][0])
        {
            case '+':
                mod = 0;
                temp1 = find(tokenize[0], array);
                temp2 = find(tokenize[2], array);
                if(temp1 > -1 && temp2 > -1)
                {
                    target1 = array[temp1];
                    target2 = array[temp2];
                    add(&tempVect, target1, target2);
                    printf("The addition of vectors %s and %s is %f, %f, %f\n", target1.name, target2.name, tempVect.x, tempVect.y, tempVect.z);
                }
                else
                {
                    printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                }
            break;
            case '-':
                mod = 0;
                temp1 = find(tokenize[0], array);
                temp2 = find(tokenize[2], array);
                if(temp1 > -1 && temp2 > -1)
                {
                    target1 = array[temp1];
                    target2 = array[temp2];
                    subtract(&tempVect, target1, target2);
                    printf("The subtraction of vectors %s and %s is %f, %f, %f\n", target1.name, target2.name, tempVect.x, tempVect.y, tempVect.z);
                }
                else
                {
                    printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                }
            break;
            case '*':
                mod = 0;
                temp1 = find(tokenize[0], array);
                temp2 = find(tokenize[2], array);
                if(temp1 == -1 || temp2 == -1) // See if at *one* of our potentials is a number, if so, we're scalar.
                {
                    if(temp1 > -1)
                    {
                        target1 = array[temp1];
                        double altarg = strtod(tokenize[2], NULL);
                        mult(&tempVect, target1, altarg);
                        printf("The multiplication of vector %s by %f is %f, %f, %f\n", target1.name, altarg, tempVect.x, tempVect.y, tempVect.z);
                    }
                    else
                    {
                        printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                    }
                }
                else // Otherwise, we're dot.
                {
                    if(temp1 > -1)
                    {
                        target1 = array[temp1];
                        target2 = array[temp2];
                        double tempVar = dotProd(target1, target2);
                        printf("The dot product of vectors %s by %s is %f\n", target1.name, target2.name, tempVar);
                    }
                    else
                    {
                        printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                    }
                }
            break;
            case 'x':
                mod = 0;
                temp1 = find(tokenize[0], array);
                temp2 = find(tokenize[2], array);
                if(temp1 > -1 && temp2 > -1)
                {
                    target1 = array[temp1];
                    target2 = array[temp2];
                    crossProd(&tempVect, target1, target2);
                    printf("The cross product of vectors %s and %s is %f, %f, %f\n", target1.name, target2.name, tempVect.x, tempVect.y, tempVect.z);
                }
                else
                {
                    printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                }
        }
    }
    if(mod == 1)
    {
        printf("Not an operation!\n");
    }
    return array;
}

// Find a name in the vector array
int find(char* name, vector array[ARRAY_SIZE])
{
    for(int i = 0; i < ARRAY_SIZE; i++)
    {
        if(strcmp(array[i].name, name) == 0 && array[i].inUse != 0)
        {
            return i;
        }
    }
    return -1;
}

// Does most of everything needed to allocate
int simpleAllocate(char* name, vector array[ARRAY_SIZE], double x, double y, double z)
{
    const char* reservedNames[] = {"-UNASSIGNED-", "--ENDFLAG--", "list", "clear", "quit", "delete"};
    const int reservedLength = 6;
    int pass = 1;
    for(int i = 0; i < reservedLength; i++)
    {
        pass *= strcmp(reservedNames[i], name);
    }
    if(pass != 0)
    {
        if(strtod(name, NULL) == 0 && (name[0] != '0' && strlen(name) > 0))
        {
            int i = allocate(name, array, x, y, z);
            if(i>-1)
            {
                printf("Vector %s is now defined with dimensions %f, %f, %f\n", array[i].name, array[i].x, array[i].y, array[i].z);
            }
            else
            {
                printf("Vector array filled! Overwrite a value or clear to assign new values.\n");
            }
        }
        else
        {
            printf("Cannot assign value, must have at least one non-numeric character in definition.\n");
        }
    }
    else
    {
        printf("Name %s is reserved; try again with a different name\n", name);
    }
    return 0;
}

// Simple as: makes a vector inherit values; still supprisingly vital
int assign(vector* vect, char* name, double x, double y, double z)
{
    strcpy(vect->name, name);
    vect->x = x;
    vect->y = y;
    vect->z = z;
    vect->inUse = 1;
    return 0;
}

// Combines the find and assign functions into one--- very nice.
// Hiearchically 1: replaces value, 
int allocate(char* name, vector array[ARRAY_SIZE], double x, double y, double z)
{
    int i = find(name, array);
    int j = -1;
    if(i > -1)
    {
        assign(&array[i], name, x, y, z);
        j = i;
    }
    else
    {
        for(int i = 0; i < ARRAY_SIZE; i++)
        {
            if(array[i].inUse == 0)
            {
                assign(&array[i], name, x, y, z);
                j = i;
                break;
            }
        }
    }
    return j;
}



int add(vector* mod, vector a, vector b)
{
    strcpy(mod->name, a.name);
    mod->x = a.x + b.x;
    mod->y = a.y + b.y;
    mod->z = a.z + b.z;
    return 0;
}

int subtract(vector* mod, vector a, vector b)
{
    strcpy(mod->name, a.name);
    mod->x = a.x - b.x;
    mod->y = a.y - b.y;
    mod->z = a.z - b.z;
    return 0;
}

int mult(vector* mod, vector a, double b)
{
    strcpy(mod->name, a.name);
    mod->x = a.x * b;
    mod->y = a.y * b;
    mod->z = a.z * b;
    return 0;
}

int dotProd(vector a, vector b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

int crossProd(vector* mod, vector a, vector b)
{
    strcpy(mod->name, a.name);
    mod->x = a.y * b.z - a.z * b.y;
    mod->y = a.x * b.y - a.y * b.x;
    mod->z = a.z * b.x - a.x * b.z;
    return 0;
}