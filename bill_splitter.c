#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double weight;
    double share;
} Person;

static void split_equal(Person *people, int n, double total) {
    double share = total / n;
    for (int i = 0; i < n; i++) {
        people[i].share = share;
    }
}

/* consume the rest of the current input line, discarding it */
static void flush_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

static int split_weighted(Person *people, int n, double total) {
    double total_weight = 0.0;

    printf("\nEnter room size for each person (e.g. 500 sq ft or just 500):\n");
    for (int i = 0; i < n; i++) {
        printf("  %-20s room size: ", people[i].name);
        if (scanf("%lf", &people[i].weight) != 1 || people[i].weight <= 0) {
            fprintf(stderr, "Error: Room size must be a positive number.\n");
            return 0;
        }
        flush_line();   /* discard " sq ft" or any other trailing text */
        total_weight += people[i].weight;
    }

    for (int i = 0; i < n; i++) {
        people[i].share = (people[i].weight / total_weight) * total;
    }
    return 1;
}

static void print_results(Person *people, int n, double total, int weighted) {
    printf("\n=== Each person owes ===\n");
    if (weighted) {
        printf("  %-20s  %-12s  %s\n", "Name", "Room Size", "Amount");
        printf("  %-20s  %-12s  %s\n", "----", "---------", "------");
        for (int i = 0; i < n; i++) {
            printf("  %-20s  %-12.1f  $%.2f\n",
                   people[i].name, people[i].weight, people[i].share);
        }
    } else {
        printf("  %-20s  %s\n", "Name", "Amount");
        printf("  %-20s  %s\n", "----", "------");
        for (int i = 0; i < n; i++) {
            printf("  %-20s  $%.2f\n", people[i].name, people[i].share);
        }
    }

    /* verify total adds up */
    double check = 0.0;
    for (int i = 0; i < n; i++) check += people[i].share;
    printf("\n  Total billed: $%.2f\n", total);
    printf("  Total owed:   $%.2f\n", check);
}

int main(void) {
    double total_bill;
    int num_people;
    int method;

    printf("=== Bill Splitter ===\n");
    printf("Split method:\n");
    printf("  1. Equal split (everyone pays the same)\n");
    printf("  2. Weighted split by room size (bigger room = more rent)\n");
    printf("Choose (1 or 2): ");
    if (scanf("%d", &method) != 1 || (method != 1 && method != 2)) {
        fprintf(stderr, "Error: Please enter 1 or 2.\n");
        return 1;
    }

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

    Person *people = malloc(num_people * sizeof(Person));
    if (!people) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return 1;
    }

    printf("Enter the names of each person:\n");
    for (int i = 0; i < num_people; i++) {
        printf("  Person %d: ", i + 1);
        if (scanf("%49s", people[i].name) != 1) {
            fprintf(stderr, "Error: Failed to read name.\n");
            free(people);
            return 1;
        }
        people[i].weight = 0.0;
        people[i].share  = 0.0;
    }

    if (method == 1) {
        split_equal(people, num_people, total_bill);
        print_results(people, num_people, total_bill, 0);
    } else {
        if (!split_weighted(people, num_people, total_bill)) {
            free(people);
            return 1;
        }
        print_results(people, num_people, total_bill, 1);
    }

    free(people);
    return 0;
}
