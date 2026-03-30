#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN  50
#define DATA_FILE     "roommates.dat"

typedef struct {
    char   name[MAX_NAME_LEN];
    double room_size;    /* 0 if not set (equal-split only household) */
    double total_owed;   /* accumulated debt across all runs           */
} Person;

/* ------------------------------------------------------------------ */
/* Input helpers                                                        */
/* ------------------------------------------------------------------ */

static void flush_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* ------------------------------------------------------------------ */
/* File I/O                                                             */
/* ------------------------------------------------------------------ */

/*
 * File format (plain text):
 *   <n>
 *   <name> <room_size> <total_owed>
 *   ...
 */
static int load_file(Person **out, int *out_n) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) return 0;

    int n;
    if (fscanf(f, "%d\n", &n) != 1 || n <= 0) {
        fclose(f);
        return 0;
    }

    Person *people = malloc(n * sizeof(Person));
    if (!people) { fclose(f); return 0; }

    for (int i = 0; i < n; i++) {
        if (fscanf(f, "%49s %lf %lf\n",
                   people[i].name,
                   &people[i].room_size,
                   &people[i].total_owed) != 3) {
            free(people);
            fclose(f);
            return 0;
        }
    }

    fclose(f);
    *out   = people;
    *out_n = n;
    return 1;
}

static int save_file(Person *people, int n) {
    FILE *f = fopen(DATA_FILE, "w");
    if (!f) {
        fprintf(stderr, "Error: Could not open %s for writing.\n", DATA_FILE);
        return 0;
    }
    fprintf(f, "%d\n", n);
    for (int i = 0; i < n; i++) {
        fprintf(f, "%s %.6f %.6f\n",
                people[i].name,
                people[i].room_size,
                people[i].total_owed);
    }
    fclose(f);
    return 1;
}

/* ------------------------------------------------------------------ */
/* Setup: enter roommates for the first time                            */
/* ------------------------------------------------------------------ */

static Person *setup_roommates(int *out_n) {
    int n;
    printf("Enter number of roommates: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        fprintf(stderr, "Error: Must be a positive integer.\n");
        return NULL;
    }
    flush_line();

    Person *people = calloc(n, sizeof(Person));
    if (!people) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        return NULL;
    }

    printf("Enter each roommate's name:\n");
    for (int i = 0; i < n; i++) {
        printf("  Person %d: ", i + 1);
        if (scanf("%49s", people[i].name) != 1) {
            fprintf(stderr, "Error: Failed to read name.\n");
            free(people);
            return NULL;
        }
        flush_line();
        people[i].room_size  = 0.0;
        people[i].total_owed = 0.0;
    }

    *out_n = n;
    return people;
}

/* ------------------------------------------------------------------ */
/* Splitting logic                                                      */
/* ------------------------------------------------------------------ */

static void split_equal(Person *people __attribute__((unused)), int n, double total, double *shares) {
    double share = total / n;
    for (int i = 0; i < n; i++)
        shares[i] = share;
}

static int split_weighted(Person *people, int n, double total, double *shares) {
    double total_weight = 0.0;

    /* use stored room sizes if available */
    int have_sizes = 1;
    for (int i = 0; i < n; i++) {
        if (people[i].room_size <= 0.0) { have_sizes = 0; break; }
    }

    if (have_sizes) {
        printf("\nUsing saved room sizes:\n");
        for (int i = 0; i < n; i++)
            printf("  %-20s %.0f sq ft\n", people[i].name, people[i].room_size);
        printf("Re-enter room sizes? (y/n): ");
        char c;
        scanf(" %c", &c);
        flush_line();
        if (c == 'y' || c == 'Y') have_sizes = 0;
    }

    if (!have_sizes) {
        printf("\nEnter room size for each person (e.g. 500 sq ft or just 500):\n");
        for (int i = 0; i < n; i++) {
            printf("  %-20s room size: ", people[i].name);
            if (scanf("%lf", &people[i].room_size) != 1 || people[i].room_size <= 0) {
                fprintf(stderr, "Error: Room size must be a positive number.\n");
                return 0;
            }
            flush_line();
        }
    }

    for (int i = 0; i < n; i++)
        total_weight += people[i].room_size;

    for (int i = 0; i < n; i++)
        shares[i] = (people[i].room_size / total_weight) * total;

    return 1;
}

/* ------------------------------------------------------------------ */
/* Display                                                              */
/* ------------------------------------------------------------------ */

static void print_bill_result(Person *people, int n, double total,
                               double *shares, int weighted) {
    printf("\n=== This bill: $%.2f ===\n", total);
    if (weighted) {
        printf("  %-20s  %-12s  %-12s  %s\n",
               "Name", "Room Size", "This Bill", "Running Total");
        printf("  %-20s  %-12s  %-12s  %s\n",
               "----", "---------", "---------", "-------------");
        for (int i = 0; i < n; i++)
            printf("  %-20s  %-12.0f  $%-11.2f  $%.2f\n",
                   people[i].name,
                   people[i].room_size,
                   shares[i],
                   people[i].total_owed);
    } else {
        printf("  %-20s  %-12s  %s\n", "Name", "This Bill", "Running Total");
        printf("  %-20s  %-12s  %s\n", "----", "---------", "-------------");
        for (int i = 0; i < n; i++)
            printf("  %-20s  $%-11.2f  $%.2f\n",
                   people[i].name,
                   shares[i],
                   people[i].total_owed);
    }
}

static void print_balances(Person *people, int n) {
    printf("\n=== Current running totals ===\n");
    printf("  %-20s  %s\n", "Name", "Total Owed");
    printf("  %-20s  %s\n", "----", "----------");
    for (int i = 0; i < n; i++)
        printf("  %-20s  $%.2f\n", people[i].name, people[i].total_owed);
}

/* ------------------------------------------------------------------ */
/* Main                                                                 */
/* ------------------------------------------------------------------ */

int main(void) {
    Person *people = NULL;
    int     n      = 0;
    int     loaded = load_file(&people, &n);

    printf("=== Bill Splitter ===\n");

    if (loaded) {
        print_balances(people, n);
        printf("\nOptions:\n");
        printf("  1. Add a new bill\n");
        printf("  2. Clear all debts (everyone paid up)\n");
        printf("  3. Change roommates (re-enter names / room sizes)\n");
        printf("  4. Quit\n");
        printf("Choose: ");

        int choice;
        if (scanf("%d", &choice) != 1) { free(people); return 1; }
        flush_line();

        if (choice == 4) {
            free(people);
            return 0;
        }
        if (choice == 2) {
            for (int i = 0; i < n; i++) people[i].total_owed = 0.0;
            save_file(people, n);
            printf("All debts cleared and saved.\n");
            free(people);
            return 0;
        }
        if (choice == 3) {
            free(people);
            people = NULL;
            n      = 0;
            loaded = 0;
        }
        /* choice == 1 falls through to bill entry below */
    }

    /* First run or roommates reset: set up roommates */
    if (!loaded) {
        people = setup_roommates(&n);
        if (!people) return 1;
    }

    /* Choose split method */
    printf("\nSplit method:\n");
    printf("  1. Equal split (everyone pays the same)\n");
    printf("  2. Weighted by room size (bigger room = more rent)\n");
    printf("Choose (1 or 2): ");
    int method;
    if (scanf("%d", &method) != 1 || (method != 1 && method != 2)) {
        fprintf(stderr, "Error: Please enter 1 or 2.\n");
        free(people);
        return 1;
    }
    flush_line();

    printf("Enter total bill amount: $");
    double total_bill;
    if (scanf("%lf", &total_bill) != 1 || total_bill < 0) {
        fprintf(stderr, "Error: Invalid bill amount.\n");
        free(people);
        return 1;
    }
    flush_line();

    double *shares = calloc(n, sizeof(double));
    if (!shares) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        free(people);
        return 1;
    }

    int weighted = 0;
    if (method == 1) {
        split_equal(people, n, total_bill, shares);
    } else {
        weighted = 1;
        if (!split_weighted(people, n, total_bill, shares)) {
            free(shares); free(people); return 1;
        }
    }

    /* Accumulate debts */
    for (int i = 0; i < n; i++)
        people[i].total_owed += shares[i];

    print_bill_result(people, n, total_bill, shares, weighted);

    if (!save_file(people, n))
        fprintf(stderr, "Warning: Could not save to %s.\n", DATA_FILE);
    else
        printf("\nSaved to %s.\n", DATA_FILE);

    free(shares);
    free(people);
    return 0;
}
