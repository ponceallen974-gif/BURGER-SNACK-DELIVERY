#ifndef RECEIPT_H
#define RECEIPT_H

#include "order.h"

void printSection(FILE *out, const char *title, const Item items[], int size) {
    char label[64];

    fprintf(out, "%s\n", title);
    for (int i = 0; i < size; i++) {
        for (int s = 0; s < items[i].count; s++) {
            const Variant *v = &items[i].opt[s];
            if (v->quantity > 0) {
                if (items[i].count > 1) {
                    snprintf(label, sizeof(label), "%s (%s)", items[i].name, v->label);
                } else {
                    snprintf(label, sizeof(label), "%s", items[i].name);
                }
                fprintf(out, "  %-22s x%d = %d\n", label, v->quantity, v->price * v->quantity);
            }
        }
    }
}

void printReceipt(FILE *out, const Item food[], const Item drink[],
                  int total, const Payment *pay) {
    time_t now = time(NULL);

    fprintf(out, "\n🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰 RECEIPT 🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰\n");
    fprintf(out, "Date/Time: %s", ctime(&now));
    fprintf(out, "➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖\n");
    printSection(out, "FOODS:", food, MENU_SIZE);
    printSection(out, "\nDRINKS:", drink, MENU_SIZE);
    fprintf(out, "➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖➖\n");
    fprintf(out, "TOTAL: %d\n", total);
    fprintf(out, "PAYMENT: %s\n", pay->method);

    if (pay->ewallet) {
        fprintf(out, "Account: *******%s\n", pay->mobile + 7);
        fprintf(out, "Ref No.: %09ld\n", pay->refNo);
        fprintf(out, "Status : PAID\n");
    } else {
        fprintf(out, "Status : Pay upon delivery\n");
    }
    fprintf(out, "🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰\n");
    fprintf(out, "Thank you for ordering!\n");
}

void saveReceipt(const Item food[], const Item drink[],
                 int total, const Payment *pay) {
    FILE *fp = fopen(RECEIPT_FILE, "a");

    if (fp == NULL) {
        printf("\nWarning: could not save receipt to %s\n", RECEIPT_FILE);
        return;
    }
    printReceipt(fp, food, drink, total, pay);
    fclose(fp);
    printf("\nReceipt saved to %s\n", RECEIPT_FILE);
}

void viewHistory(void) {
    FILE *fp = fopen(RECEIPT_FILE, "r");
    char line[128];

    if (fp == NULL) {
        printf("\nNo order history yet.\n");
        return;
    }

    printf("\n🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰 ORDER HISTORY 🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰\n");
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    fclose(fp);
}

#endif
