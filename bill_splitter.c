#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50

int main(void) {
    double total_bill;
    int num_people;

    printf("=== Bill Splitter ===\n");
    printf("Enter total bill amount: $");
    if (scanf("%lf", &total_bill) != 1 || total_bill < 0) {
        fprintf(stderr, "Error: Invalid bill amount.\n");
        return 1;
    }

    printf("Enter number of people: ");
    if (scanf("%d", &num_people) != 1 || num_people <= 0) {
        fprintf(stderr, "Error: Number of people must be a positive integer.\n");
        return 1;
    }

    char (*names)[MAX_NAME_LEN] = malloc(num_people * sizeof(*names));
    if (!names) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return 1;
    }

    printf("Enter the names of each person:\n");
    for (int i = 0; i < num_people; i++) {
        printf("  Person %d: ", i + 1);
        if (scanf("%49s", names[i]) != 1) {
            fprintf(stderr, "Error: Failed to read name.\n");
            free(names);
            return 1;
        }
    }

    double share = total_bill / num_people;

    printf("\n=== Each person owes ===\n");
    for (int i = 0; i < num_people; i++) {
        printf("  %-20s $%.2f\n", names[i], share);
    }
    printf("Total: $%.2f  |  People: %d  |  Each: $%.2f\n",
           total_bill, num_people, share);

    free(names);
    return 0;
}
