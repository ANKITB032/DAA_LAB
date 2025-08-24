#include <stdio.h>
#define SIZE 100

int stack[SIZE];
int top = -1;

// Function declarations
void push(int value);
void pop();
void peek();
void isEmpty();
void isFull();
void display();

int main() {
    int choice, value;

    while (1) {
        printf("\nMenu:\n");
        printf("1. Push an element\n");
        printf("2. Pop an element\n");
        printf("3. Peek (Top element)\n");
        printf("4. Check if stack is empty\n");
        printf("5. Check if stack is full\n");
        printf("6. Display all elements\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            push(value);
            break;
        case 2:
            pop();
            break;
        case 3:
            peek();
            break;
        case 4:
            isEmpty();
            break;
        case 5:
            isFull();
            break;
        case 6:
            display();
            break;
        case 7:
            return 0;
        default:
            printf("Invalid choice!\n");
        }
    }
}

void push(int value) {
    if (top == SIZE - 1) {
        printf("Stack Overflow\n");
    } else {
        stack[++top] = value;
        printf("%d pushed onto stack\n", value);
    }
}

void pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
    } else {
        printf("Popped element: %d\n", stack[top--]);
    }
}

void peek() {
    if (top == -1) {
        printf("Stack is empty\n");
    } else {
        printf("Top element: %d\n", stack[top]);
    }
}

void isEmpty() {
    if (top == -1)
        printf("Stack is empty\n");
    else
        printf("Stack is not empty\n");
}

void isFull() {
    if (top == SIZE - 1)
        printf("Stack is full\n");
    else
        printf("Stack is not full\n");
}

void display() {
    if (top == -1) {
        printf("Stack is empty\n");
    } else {
        printf("Stack: ");
        for (int i = 0; i <= top; i++) {
            printf("%d ", stack[i]);
        }
        printf("\n");
    }
}
