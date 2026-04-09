 #include <stdio.h>
#include <string.h>

#define MAX 100
#define MAX_LEN 100

typedef struct {
    char items[MAX][MAX_LEN];
    int top;
} Stack;

void init(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX - 1;
}

void push(Stack *s, char action[]) {
    if (!isFull(s)) {
        strcpy(s->items[++s->top], action);
    }
}

char* pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->items[s->top--];
    }
    return NULL;
}

int main() {
    Stack undo, redo;
    init(&undo);
    init(&redo);

    int n;
    printf("Enter number of operations: ");
    scanf("%d", &n);
    getchar();

    char action[MAX_LEN];

    for (int i = 0; i < n; i++) {
        int choice;
        printf("\n1.Perform 2.Undo 3.Redo\n");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter action: ");
            fgets(action, MAX_LEN, stdin);
            action[strcspn(action, "\n")] = 0;

            push(&undo, action);
            init(&redo); // clear redo
        }
        else if (choice == 2) {
            char *a = pop(&undo);
            if (a) {
                push(&redo, a);
                printf("Undo: %s\n", a);
            } else {
                printf("Nothing to undo\n");
            }
        }
        else if (choice == 3) {
            char *a = pop(&redo);
            if (a) {
                push(&undo, a);
                printf("Redo: %s\n", a);
            } else {
                printf("Nothing to redo\n");
            }
        }
    }

    return 0;
}
