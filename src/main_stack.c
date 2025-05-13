#include "stack.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#ifndef TESTS
int main(void) {
    // printf("Custom dc started...\nPlease enter your command:\n");
    int ch;
    int isFillingFloor = 1;
    int decimalShown = 0;
    Stack *dcStack = createStack();
    Stack *floorStack = createStack();
    Stack *fracPartStack = createStack();
    while ((ch = getchar()) != EOF) {
        //Is it a number?
        if (ch < 48 || 57 < ch) { //Not a number.
            if (!isStackEmpty(floorStack)) {
                if (ch != 46) {
                    empile(fromFloorStackToF0(floorStack)+fromFracPartStackToF1(fracPartStack), dcStack);
                    freeStack(floorStack);
                    freeStack(fracPartStack);
                    floorStack = createStack();
                    fracPartStack = createStack();
                    isFillingFloor = 1;
                }
            } else {
                if (ch == 46) {
                    empile(0.0F, floorStack);
                }
            }

            switch (ch) {
            case 112: //p-command : print the top of the stack
                if (!isStackEmpty(dcStack)) {
                    printFloat(getTopOfStack(dcStack), decimalShown);
                } else {
                    printf("Empty stack...\n");
                }
                break;
            case 102: //f-command : print the stack
                printStack(dcStack);
                break;
            case 99: //c-command : delete the stack
                freeStack(dcStack);
                dcStack = createStack();
                break;
            case 100: //d-command : duplicate the top of the stack
                empile(getTopOfStack(dcStack), dcStack);
                break;
            case 107: //k-command : number of decimals to show for floats
                decimalShown = updateDecimalShown(dcStack);
                break;
            case 43: //+-command : Addition
                additionForStack(dcStack);
                break;
            case 45: //--command : Subtraction
                subtractionForStack(dcStack);
                break;
            case 42: //*-command : Multiplication
                multiplicationForStack(dcStack);
                break;
            case 47: ///-command : Division
                divisionForStack(dcStack);
                break;
            case 46: //.-command : Start filling the fractional part of our float 
                isFillingFloor = 0;
                break;
            }
        } else { //Is a number.
            if (isFillingFloor) {
                empile((ch-48), floorStack);
            } else {
                empile((ch-48), fracPartStack);
            }
        }
        //printf("ch: %f\n", ch);
    }

    freeStack(dcStack);
    freeStack(floorStack);
    freeStack(fracPartStack);
}
#endif
