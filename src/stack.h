#ifndef STACK_H
#define STACK_H

typedef struct _Element {
    float value;
    struct _Element *next;
} Element;

Element *createElement(float value, Element *next);
void freeElements(Element *elem);

typedef struct _Stack {
    Element *head;
} Stack;

Stack *createStack(void);
void freeStack(Stack *stack);

void empile(float value, Stack *stack);
float depile(Stack *stack);
int isStackEmpty(Stack *stack);
float getTopOfStack(Stack *stack);

int getLengthOfStack(Stack *stack);

void printStack(Stack *stack);

// Fonction dans le main de DC
float fromFloorStackToF0(Stack *stack);
float fromFracPartStackToF1(Stack *stack);
void additionForStack(Stack *stack);
void subtractionForStack(Stack *stack);
void multiplicationForStack(Stack *stack);
void divisionForStack(Stack *stack);
int updateDecimalShown(Stack* stack);
void printFloat(float value, int decimalShown);

#endif
