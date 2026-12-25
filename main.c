# Dynamic-Stack-Flood-Alert
A Dynamic Stack Flood Alert System for real-time water-level monitoring, flood risk detection, and early warning alerts to improve disaster preparedness and public safety.
#include <stdio.h>
#include <stdlib.h>

int *stack;
int top = -1;
int capacity = 2;

// Increase stack capacity
void resizeStack()
{
    capacity *= 2;
    stack = (int *)realloc(stack, capacity * sizeof(int));

    if (stack == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }
}

// Push water level reading
void push(int level)
{
    if (top == capacity - 1)
        resizeStack();

    stack[++top] = level;
    printf("Water level %d mm added successfully.\n", level);
}

// Pop water level reading
void pop()
{
    if (top == -1)
        printf("Stack is empty!\n");
    else
        printf("Removed water level: %d mm\n", stack[top--]);
}

// Display readings
void display()
{
    int i;

    if (top == -1)
    {
        printf("No water level readings available.\n");
        return;
    }

    printf("\nWater Level Readings (Top to Bottom):\n");

    for (i = top; i >= 0; i--)
        printf("%d mm\n", stack[i]);
}

// Check flood alert
void floodAlert()
{
    if (top == -1)
        printf("No readings available.\n");
    else if (stack[top] >= 500)
        printf("FLOOD ALERT! High water level detected!\n");
    else
        printf("Normal water level. No flood alert.\n");
}

int main()
{
    int choice, level;

    stack = (int *)malloc(capacity * sizeof(int));

    if (stack == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    while (1)
    {
        printf("\n===== FLOOD ALERT SENSOR BUFFER =====\n");
        printf("1. Add Water Level Reading\n");
        printf("2. Remove Latest Reading\n");
        printf("3. Display Readings\n");
        printf("4. Check Flood Alert\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            break;
        }

        switch (choice)
        {
            case 1:
                printf("Enter water level in mm: ");
                if (scanf("%d", &level) != 1 || level < 0)
                {
                    printf("Invalid water level!\n");
                    while (getchar() != '\n');
                    break;
                }
                push(level);
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                floodAlert();
                break;

            case 5:
                free(stack);
                printf("Program terminated successfully.\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    free(stack);
    return 0;
}
