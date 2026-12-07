#ifndef ORDER_H
#define ORDER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MENU_SIZE      5
#define RECEIPT_FILE   "Receipts.txt"
#define OTP_ATTEMPTS   3
#define MAX_SIZES      4

typedef struct {
    char label[16];
    int price;
    int quantity;
} Variant;

typedef struct {
    char name[30];
    int count;
    Variant opt[MAX_SIZES];
} Item;

typedef struct {
    char method[20];
    char mobile[30];
    long refNo;
    int ewallet;
} Payment;

/* ---------- Input and helpers ---------- */

void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput closed. Goodbye!\n");
        exit(0);
    }
    buf[strcspn(buf, "\n")] = '\0';
}

int readInt(const char *prompt, int *out) {
    char buf[64];
    char *end;
    long value;

    readLine(prompt, buf, sizeof(buf));
    value = strtol(buf, &end, 10);

    if (end == buf || *end != '\0') {
        return 0;
    }
    *out = (int)value;
    return 1;
}

void delay(int seconds) {
    time_t end = time(NULL) + seconds;
    while (time(NULL) < end) {
    }
}

void loading(const char *text) {
    printf("%s", text);
    for (int i = 0; i < 3; i++) {
        delay(1);
        printf(".");
        fflush(stdout);
    }
    printf("\n");
}

/* ---------- Menu and ordering ---------- */

void showMenu(const char *title, const Item items[], int size) {
    printf("\n ____________________________________\n");
    printf("| %-34s |\n", title);
    printf("|____________________________________|\n");
    printf("|%-4s%-16s%-16s|\n", "No.", "Name", "Price");
    printf("|____________________________________|\n");

    for (int i = 0; i < size; i++) {
        if (items[i].count == 1) {
            printf("|%-4d%-16s%-16d|\n", i + 1, items[i].name, items[i].opt[0].price);
        } else {
            printf("|%-4d%-32s|\n", i + 1, items[i].name);
            for (int s = 0; s < items[i].count; s++) {
                printf("|%-4s%-16s%-16d|\n", "", items[i].opt[s].label, items[i].opt[s].price);
            }
        }
    }
    printf("|____________________________________|\n");
}

void takeOrder(const char *title, Item items[], int size) {
    int choice, sizeChoice, qty;
    char prompt[40];

    while (1) {
        showMenu(title, items, size);

        if (!readInt("\nChoose item (1-5), Enter 0 to proceed: ", &choice)) {
            printf("Please enter a number only!\n");
            continue;
        }
        if (choice == 0) {
            break;
        }
        if (choice < 1 || choice > size) {
            printf("Invalid choice!\n");
            continue;
        }

        Item *it = &items[choice - 1];
        sizeChoice = 1;

        if (it->count > 1) {
            printf("\n%s - choose size:\n", it->name);
            for (int s = 0; s < it->count; s++) {
                printf("  %d. %-8s %d\n", s + 1, it->opt[s].label, it->opt[s].price);
            }
            snprintf(prompt, sizeof(prompt), "Size (1-%d): ", it->count);
            if (!readInt(prompt, &sizeChoice) || sizeChoice < 1 || sizeChoice > it->count) {
                printf("Invalid size!\n");
                continue;
            }
        }

        if (!readInt("How many? : ", &qty) || qty <= 0) {
            printf("Invalid!\n");
            continue;
        }
        it->opt[sizeChoice - 1].quantity += qty;
    }
}

int calcTotal(const Item items[], int size) {
    int total = 0;
    for (int i = 0; i < size; i++) {
        for (int s = 0; s < items[i].count; s++) {
            total += items[i].opt[s].price * items[i].opt[s].quantity;
        }
    }
    return total;
}

int hasItems(const Item items[], int size) {
    for (int i = 0; i < size; i++) {
        for (int s = 0; s < items[i].count; s++) {
            if (items[i].opt[s].quantity > 0) {
                return 1;
            }
        }
    }
    return 0;
}

#endif