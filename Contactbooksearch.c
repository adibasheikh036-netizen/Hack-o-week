#include <stdio.h>
#include <string.h>

#define MAX 100

struct Contact {
    char name[50];
    char phone[15];
};

// Sort contacts alphabetically
void sortContacts(struct Contact c[], int n) {
    struct Contact temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(c[i].name, c[j].name) > 0) {
                temp = c[i];
                c[i] = c[j];
                c[j] = temp;
            }
        }
    }
}

// Binary search
int binarySearch(struct Contact c[], int n, char key[]) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = (low + high) / 2;
        int cmp = strcmp(c[mid].name, key);

        if (cmp == 0)
            return mid;
        else if (cmp < 0)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int main() {
    struct Contact c[MAX];
    int n;

    // Read number of contacts
    scanf("%d", &n);

    // Read contacts
    for (int i = 0; i < n; i++) {
        scanf("%s %s", c[i].name, c[i].phone);
    }

    // Sort contacts
    sortContacts(c, n);

    // Print sorted contacts
    for (int i = 0; i < n; i++) {
        printf("%s %s\n", c[i].name, c[i].phone);
    }

    // Search name
    char key[50];
    scanf("%s", key);

    int result = binarySearch(c, n, key);

    if (result != -1)
        printf("Found\n");
    else
        printf("Not Found\n");

    return 0;
}
