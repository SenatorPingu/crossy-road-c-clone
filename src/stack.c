#include "stack.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

Element *createElement(float value, Element *next) {
    Element *newElem = (Element*) malloc(sizeof(Element));
    newElem->value = value;
    newElem->next = next;
    return newElem;
}

void freeElements(Element *elem) {
    if (elem != NULL) {
        freeElements(elem->next);
        free(elem);
    }
}

Stack *createStack(void) {
    Stack *newStack = (Stack*) malloc(sizeof(Stack));
    newStack->head = NULL;
    return newStack;
}

void freeStack(Stack *stack) {
    freeElements(stack->head);
    free(stack);
}

void empile(float value, Stack *stack) {
    Element* new_elem = createElement(value, stack->head);
    stack->head = new_elem;
}

float depile(Stack *stack) {
    if (!isStackEmpty(stack)) {
        Element *elemToRemove = stack->head; //Store to free
        float floatToReturn = elemToRemove->value; //Store to return
        stack->head = stack->head->next; //Move the head
        free(elemToRemove);
        return floatToReturn;
    } else {
        return 0.0F;
    }
}

int isStackEmpty(Stack *stack) {
    if (stack != NULL) {
        return (stack->head == NULL);
    }
    return 0; //Isn't a stack so isn't empty.
}

float getTopOfStack(Stack *stack) {
    if (!isStackEmpty(stack)) {
        return (stack->head->value);
    }
    return 0.0F;
}

void printStack_aux(Element *elem) {
    if (elem == NULL) {
        return;
    }

    if (elem->next == NULL) {
        printf("%f", elem->value);
    } else {
        printf("%f,", elem->value);
        printStack_aux(elem->next);
    }
}

void printStack(Stack *stack) {
    if (!isStackEmpty(stack)) {
        printf("[|");
        printStack_aux(stack->head);
        printf("|]\n");
    } else {
        printf("Empty stack. Nothing to show.\n");
    }
}

int getLengthOfStack_aux(Element *elem) {
    if (elem == NULL) {
        return 0;
    } else {
        return (1+getLengthOfStack_aux(elem->next));
    }
}

int getLengthOfStack(Stack *stack) {
    if (isStackEmpty(stack)) {
        return 0;
    } else {
        return getLengthOfStack_aux(stack->head);
    }
}

/// Fonction dans le main de DC
float fromFloorStackToF0(Stack *stack) {
    int mult = 0;
    float sum = 0.0F;
    while (!isStackEmpty(stack)) {
        sum += (float)(pow(10, mult)) * depile(stack);
        mult++;
    }
    return sum;
}

float fromFracPartStackToF1(Stack *stack) {
    int mult = -(getLengthOfStack(stack));
    float sum = 0;
    while (!isStackEmpty(stack)) {
        sum += (float)(pow(10, mult)) * depile(stack);
        mult++;
    }
    return sum;
}

void additionForStack(Stack *stack) {
    float a = depile(stack);
    float b = depile(stack);
    empile(b+a, stack);
}

void subtractionForStack(Stack *stack) {
    float a = depile(stack);
    float b = depile(stack);
    empile(b-a, stack);
}

void multiplicationForStack(Stack *stack) {
    float a = depile(stack);
    float b = depile(stack);
    empile(b*a, stack);
}

void divisionForStack(Stack *stack) {
    float a = depile(stack);
    float b = depile(stack);
    empile(b/a, stack);
}

int updateDecimalShown(Stack* stack) {
    return (int)(depile(stack));
}

void printFloat(float value, int decimalShown) {
    int floorOfFloat = (int)(value);
    printf("%d",floorOfFloat);
    if (decimalShown > 0) {
        printf(".");
        float movedFloat = value;
        for (int i = 0; i < decimalShown; i++) {
            movedFloat *= 10;
            printf("%d", (int)(movedFloat)%10);
        }
    }
    printf("\n");
}
