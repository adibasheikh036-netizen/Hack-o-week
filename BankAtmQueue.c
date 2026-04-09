#include <stdio.h>
#define SIZE 5

int queue[SIZE];
int front = -1, rear = -1;

// Enqueue Operation (Add Customer)
void enqueue(int value) {
    if ((front == 0 && rear == SIZE - 1) || (front == rear + 1)) {
        printf("ATM Queue is Full\n");
        return;
    }

    if (front == -1) {  // First element
        front = rear = 0;
    } 
    else if (rear == SIZE - 1) {
        rear = 0;  // Circular increment
    } 
    else {
        rear++;
    }

    queue[rear] = value;
    printf("Customer %d added to queue\n", value);
}

// Dequeue Operation (Serve Customer)
void dequeue() {
    if (front == -1) {
        printf("ATM Queue is Empty\n");
        return;
    }

    printf("Customer %d served\n", queue[front]);

    if (front == rear) {  // Only one element
        front = rear = -1;
    } 
    else if (front == SIZE - 1) {
        front = 0;  // Circular increment
    } 
    else {
        front++;
    }
}

// Display Queue
void display() {
    if (front == -1) {
        printf("Queue is Empty\n");
        return;
    }

    int i = front;
    printf("Current Queue: ");

    while (1) {
        printf("%d ", queue[i]);
        if (i == rear)
            break;
        i = (i + 1) % SIZE;
    }
    printf("\n");
}

// Main Function
int main() {
    int choice, value;

    while (1) {
        printf("\n--- ATM Circular Queue ---\n");
        printf("1. Add Customer (Enqueue)\n");
        printf("2. Serve Customer (Dequeue)\n");
        printf("3. Display Queue\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Customer ID: ");
                scanf("%d", &value);
                enqueue(value);
                break;

            case 2:
                dequeue();
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
