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
#include "vector.h"
#include "linkedList.h"

// -- Function Definitions --
linkNode* find(char* name, linkNode* root);
linkNode* search(char* name, linkNode* root);
linkNode allocate(char* name, linkNode* root, double x, double y, double z);
int simpleAllocate(char* name, linkNode* root, double x, double y, double z);
int delete(char* name, linkNode* root);
int clear(linkNode* root);
int add(vector* mod, vector a, vector b);
int subtract(vector* mod, vector a, vector b);
int mult(vector* mod, vector a, double b);
int dotProd(vector a, vector b);
int crossProd(vector* mod, vector a, vector b);
int save(char* fileName, linkNode* root);
int open(char* fileName, linkNode* root);

int parse(char* input, linkNode* root)
{
    int mod = 1;
    int out = 0;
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
        // Single input, Simple actions.
        mod = 0;
        // Build a list.
        if(strcmp(tokenize[0], "list") == 0)
        {
            if(strcmp(root->node.name, "") != 0)
            {
                for(linkNode* x = root; x != NULL; x = x->next)
                {
                    printf("\n%-12s, %12lf, %12lf, %12lf", x->node.name, x->node.x, x->node.y, x->node.z);
                }
                printf("\n");
            }
            else
            {
                printf("No vectors are saved! assign one with \"(name) = [x] [y] [z]\"\n");
            }
        }
        // Empty the array
        else if(strcmp(tokenize[0], "clear") == 0)
        {
            clear(root);
            printf("Vector array cleaned!\n");
        }
        else if(strcmp(tokenize[0], "quit") == 0)
        {
            clear(root);
            free(root);
            out = -1;
        }
        // See if they input the help flag
        else if(strcmp(tokenize[0], "-h") == 0)
        {
            printf("\n\n\
>> Functions\n\
\t> list: Prints a list of all defined vectors\n\
\t> clear: Clears all defined vectors, giving a clean slate to work with\n\
\t> quit: Quits vectlab\n\
\t> delete x: deletes *x* in the vector array\n\
\t> save x: saves a file with the name *x*\n\
\t> load x: opens a file from the name *x*\n\
\n\
>> Format\n\
\t> a = 1 2 3\n\
\t\t> Defines a vector of the given lengths\n\
\t> a = b + c |or| b + c\n\
\t\t> Does an operation between 2 vectors and stores it;\n\
\t\tsupported operations are addition, subtraction, scalar multiplication, cross product, and dot product (return only)\n\n");
        }
        // Otherwise, assume the user is looking to display a stored vector
        else
        {
            linkNode* found = find(tokenize[0], root);
            if(found != NULL)
            {
                printf("Vector %s is %f, %f, %f\n", found->node.name, found->node.x, found->node.y, found->node.z);
            }
            else
            {
                printf("No vector with that name has been found; try \"list\" to check the whole array.\n");
            }
        }
    }
    else if(numTokens == 1)
    {
        // Double input, actionable actions
        if(strcmp(tokenize[0], "delete") == 0)
        {
            mod = 0;
            int temp = delete(tokenize[1], root);
            if(temp != -1)
            {
                printf("Successfully deleted vector %s\n", tokenize[1]);
            }
            else
            {
                printf("Vector not found; see \"list\" for currently defined vectors\n");
            }
        }
        else if(strcmp(tokenize[0], "save") == 0)
        {
            mod = 0;
            save(tokenize[1], root);
        }
        else if(strcmp(tokenize[0], "open") == 0 || strcmp(tokenize[0], "load") == 0)
        {
            mod = 0;
            open(tokenize[1], root);
        }
    }
    // Assignment, sets the next clear value in the vector array to the following result
    else if(strcmp(tokenize[1], "=") == 0)
    {
        mod = 0;
        vector tempVect = {"", 0, 0, 0};
        linkNode* temp1 = find(tokenize[2], root);
        linkNode* temp2 = find(tokenize[4], root);
        if (temp1 != NULL && temp2 != NULL)
        {
            switch(tokenize[3][0])
            {
                case '+': // Assignment addition
                    add(&tempVect, temp1->node, temp2->node);
                    simpleAllocate(tokenize[0], root, tempVect.x, tempVect.y, tempVect.z);
                break;
                case '-': // Assignment subtraction
                    subtract(&tempVect, temp1->node, temp2->node);
                    simpleAllocate(tokenize[0], root, tempVect.x, tempVect.y, tempVect.z);
                break;
                case '*': // Assignment dot product -- can't work, given that dot product returns a scalar!
                    printf("Dot products return a scalar value, and as such cannot be assigned; try again without assignment\n");
                break;
                case 'x': // Assignment cross product
                    crossProd(&tempVect, temp1->node, temp2->node);
                    simpleAllocate(tokenize[0], root, tempVect.x, tempVect.y, tempVect.z);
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
                        mult(&tempVect, temp2->node, potential1);
                        simpleAllocate(tokenize[0], root, tempVect.x, tempVect.y, tempVect.z);
                    }
                    else
                    {
                        mult(&tempVect, temp1->node, potential2);
                        simpleAllocate(tokenize[0], root, tempVect.x, tempVect.y, tempVect.z);
                    }
                }
                else // Decimal multiplication, report.
                {
                    printf("Scalar multiplication requires a vector and a decimal number, please try again.\n");
                }
            }
            else // See if it's assignment...
            {
                if((tokenize[3][0] >= '0' && tokenize[3][0] <= '9') || tokenize[3][0] == '.')
                {
                    double in1 = strtod(tokenize[2], NULL);
                    double in2 = strtod(tokenize[3], NULL);
                    double in3 = strtod(tokenize[4], NULL);
                    simpleAllocate(tokenize[0], root, in1, in2, in3);
                }
                else
                {
                    printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                }
            }
        }
    }
    else
    {
        vector tempVect = {"", 0, 0, 0};
        linkNode* temp1 = find(tokenize[0], root);
        linkNode* temp2 = find(tokenize[2], root);
        // Calculation, simply print the result
        switch(tokenize[1][0])
        {
            case '+':
                mod = 0;
                if(temp1 != NULL && temp2 != NULL)
                {
                    add(&tempVect, temp1->node, temp2->node);
                    printf("The addition of vectors %s and %s is %f, %f, %f\n", temp1->node.name, temp2->node.name, tempVect.x, tempVect.y, tempVect.z);
                }
                else
                {
                    printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                }
            break;
            case '-':
                mod = 0;
                if(temp1 != NULL && temp2 != NULL)
                {
                    subtract(&tempVect, temp1->node, temp2->node);
                    printf("The subtraction of vectors %s and %s is %f, %f, %f\n", temp1->node.name, temp2->node.name, tempVect.x, tempVect.y, tempVect.z);
                }
                else
                {
                    printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                }
            break;
            case '*':
                mod = 0;
                if(temp1 == NULL || temp2 == NULL) // See if at *one* of our potentials is a number, if so, we're scalar.
                {

                    if(temp1 != NULL)
                    {
                        double altarg = strtod(tokenize[2], NULL);
                        mult(&tempVect, temp1->node, altarg);
                        printf("The multiplication of vector %s by %f is %f, %f, %f\n", temp1->node.name, altarg, tempVect.x, tempVect.y, tempVect.z);
                    }
                    else if(temp2 != NULL)
                    {
                        double altarg = strtod(tokenize[4], NULL);
                        mult(&tempVect, temp2->node, altarg);
                        printf("The multiplication of vector %s by %f is %f, %f, %f\n", temp2->node.name, altarg, tempVect.x, tempVect.y, tempVect.z);
                    }
                    else
                    {
                        printf("Provided names are not defined; see \"list\" for currently defined vector names\n");
                    }
                }
                else // Otherwise, we're dot.
                {
                    double tempVar = dotProd(temp1->node, temp2->node);
                    printf("The dot product of vectors %s by %s is %f\n", temp1->node.name, temp2->node.name, tempVar);
                }
            break;
            case 'x':
                mod = 0;
                if(temp1 != NULL && temp2 != NULL)
                {
                    crossProd(&tempVect, temp1->node, temp2->node);
                    printf("The cross product of vectors %s and %s is %f, %f, %f\n", temp1->node.name, temp2->node.name, tempVect.x, tempVect.y, tempVect.z);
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
    return out;
}

// Find a name in the vector array
linkNode* find(char* name, linkNode* root)
{
    for(linkNode* x = root; x != NULL; x = x->next)
    {
        // If names match, return the linknode
        if(strcmp(x->node.name, name) == 0)
        {
            return x;
        }
    }
    return NULL;
}

// Either find a name or return the last node
linkNode* search(char* name, linkNode* root)
{
    linkNode* x = root;
    if(x != NULL) // Make sure we don't explode by checking next on a null list
    {
        while(x->next != NULL)
        {
            // If names match, return the linknode
            if(strcmp(x->node.name, name) == 0)
            {
                return x;
            }
            x = x->next;
        }
    }
    return x;
}

// Does most of everything needed to allocate
int simpleAllocate(char* name, linkNode* root, double x, double y, double z)
{
    const char* reservedNames[] = {"list", "clear", "quit", "delete", "save", "open"};
    const int reservedLength = 6;
    int pass = 1;
    // Make sure the user does not input an illegal vector name
    for(int i = 0; i < reservedLength; i++)
    {
        pass *= strcmp(reservedNames[i], name);
    }
    if(pass != 0)
    {
        // Make sure the name has at least some non-numeric character to avoid errors with dot product.
        if(strtod(name, NULL) == 0 && (name[0] != '0' || strlen(name) > 0))
        {
            linkNode i = allocate(name, root, x, y, z);
            // No need to be careful, there should always be room.
            printf("Vector %s is now defined with dimensions %f, %f, %f\n", i.node.name, i.node.x, i.node.y, i.node.z);
        }
        else
        {
            printf("Cannot assign value, name cannot start with a numeric character!\n");
        }
    }
    else
    {
        printf("Name %s is reserved or undefined; try again with a different name\n", name);
    }
    return 0;
}

// Combines the find and assign functions into one--- very nice. Time inefficient, Might imporve later.
// Hiearchically 1: replaces value, 2: appends value to the list
linkNode allocate(char* name, linkNode* root, double x, double y, double z)
{
    linkNode* target = search(name, root);
    // Name is already defined, overwrite it.
    if(strcmp(name, target->node.name) == 0)
    {
        strcpy(target->node.name, name);
        target->node.x = x;
        target->node.y = y;
        target->node.z = z;
    }
    // Name is not already defined...
    else
    {
        // linkedlist is not instantiated, do so.
        if(strcmp(target->node.name, "") == 0)
        {
            strcpy(root->node.name, name);
            root->node.x = x;
            root->node.y = y;
            root->node.z = z;
        }
        // linkedlist is instantiated, put the new value at the end.
        else
        {
            linkNode* adder = target;
            target = (linkNode*)malloc(sizeof(linkNode));
            adder->next = target;
            target->previous = adder;
            target->next = NULL;
            strcpy(target->node.name, name);
            target->node.x = x;
            target->node.y = y;
            target->node.z = z;
        }
    }
    return *target;
}

// Removes the data from a node
void scrub(linkNode* target)
{
    target->next = NULL;
    target->previous = NULL;
    strcpy(target->node.name, "");
    target->node.x = 0;
    target->node.y = 0;
    target->node.z = 0;
}

// Deletes a linknode from the array
// Remember, we cannot free root until the program is done!
int delete(char* name, linkNode* root)
{
    linkNode* x = find(name, root);
    if(x == root)
    {
        // We're deleting root, but there's no other values!
        if(x->next == NULL)
        {
            // Simply remove any data from the root.
            scrub(x);
            return 0;
        }
        // Deleting root, but there is another linkNode after it.
        else
        {
            // Set the root to the next value, and then remove the now defunct next linkNode
            linkNode* x = root->next;
            root->node = x->node;
            root->next = x->next;
            free(x);
            return 0;
        }
    }
    else if(x != NULL)
    {
        // In all other cases that have a definite target, we remove the linkNode and stitch the array back together.
        linkNode* y = x->previous;
        linkNode* z = x->next;
        free(x);
        if(y != NULL)
            y->next = z;
        if(z != NULL)
            z->previous = y;
        return 0;
    }
    return -1;
}

// Deletes *everything*
int clear(linkNode* root)
{
    linkNode* x = root->next;
    while(x != NULL)
    {
        // This is the quintessential use for pointer memory, so elegant..
        linkNode* next = x->next;
        free(x);
        x = next;
    }
    scrub(root);
    return 0;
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

// Saves a file
int save(char* fileName, linkNode* root)
{
    char* testX = fileName;
    // Make sure no illegal charcters are used
    char* test = strtok(testX, ", !?|'\"");
    if(strcmp(test, fileName) == 0)
    {
        FILE* temp = fopen(fileName, "w+");
        if(strcmp(root->node.name, "") != 0)
        {
            for(linkNode* x = root; x != NULL; x = x->next)
            {
                char buffer[100];
                sprintf(buffer, "%s, %lf, %lf, %lf\n", x->node.name, x->node.x, x->node.y, x->node.z);
                fputs(buffer, temp);
            }
            fclose(temp);
            printf("Saved Successfully!\n");
            return 0;
        }
        else
        {
            printf("No vectors are defined, define some with x = a b c\n");
            return -1;
        }
    }
    else
    {
        printf("Illegal file name, try again.\n");
        return -1;
    }
}

// loads a file, effectively rebuilding the array from ~~scratch~~ a file.
int open(char* fileName, linkNode* root)
{
    FILE* temp = fopen(fileName, "r+");
    if(temp != NULL)
    {
        clear(root);
        char* name;
        double gX, gY, gZ;
        char buffer[100];
        for(char* x = fgets(buffer, 100, temp); x != NULL; x = fgets(buffer, 100, temp))
        {
            name = strtok(x, ", ");
            gX = strtod(strtok(NULL, ", "), NULL);
            gY = strtod(strtok(NULL, ", "), NULL);
            gZ = strtod(strtok(NULL, ", "), NULL);
            allocate(name, root, gX, gY, gZ);
        }
        fclose(temp);
        printf("Opened Successfully!\n");
        return 0;
    }
    else
    {
        printf("File Not found, try again.\n");
        return -1;
    }
}