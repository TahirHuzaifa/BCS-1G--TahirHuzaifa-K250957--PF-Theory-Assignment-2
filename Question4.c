#include <stdio.h>

int push(int Top, int stack[10]) {
    int value;
    if (Top <= 9){
        printf("Enter value to push: ");
        scanf("%d", &value);
        stack[Top] = value;
        Top += 1;
        printf("Value pushed Successfully\n\n");
        return Top;
    }
    else {
        printf("Overflow Error, Stack is Full\n\n");
        return Top;
    }
}

int pop(int Top) {
    if (Top > 0){
        Top -= 1; 
        printf("Value popped Successfully\n\n");
        return Top;
    } 
    else{
        printf("Underflow Error, Stack is Empty\n\n");
        return Top;
    }
}


void peek(int Top, int stack[10]) {
    if (Top > 0){ 
        printf("The value at top of the stack = %d\n\n", stack[Top - 1]);
    } 
    else{
        printf("Stack is Empty, nothing to peek.\n\n");
    }
}

void display_Stack(int Top, int stack[10]) {
    int i;
    if (Top == 0) {
        printf("Stack is Empty.\n\n");
    }
    else{
        printf("Stack elements are: \n");
    
        for (i = Top-1; i >=0; i--){
            printf("\t%d\n", stack[i]);
        }
        printf("\n\n");
    }
}

int main() {
    int Top = 0;
    int stack[10] = {0}; 
    int choice;

    
    do{
        
        printf("STACK OPERATIONS MENU\n");
        printf("---------------------\n");
        printf("1. PUSH (Insert an element)\n");
        printf("2. POP (Remove top element)\n");
        printf("3. PEEK (Display top element)\n");
        printf("4. DISPLAY STACK (Show all elements)\n");
        printf("5. EXIT PROGRAM\n");
        printf("---------------------\n");
        printf("Enter your choice: ");

        
        scanf("%d", &choice);
        printf("\n");

        
        switch (choice) {
            case 1:
                Top = push(Top, stack);
                break;

            case 2:
                Top = pop(Top);
                break;

            case 3:
                peek(Top, stack);
                break;

            case 4:
                display_Stack(Top, stack);
                break;

            case 5:
                printf("Exiting program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n\n");
        }
    } while(choice!=5);

    return 0;
}
