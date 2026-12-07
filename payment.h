#ifndef PAYMENT_H
#define PAYMENT_H

#include "order.h"

int isValidMobile(const char *num) {
    if (strlen(num) != 11 || num[0] != '0' || num[1] != '9') {
        return 0;
    }
    for (int i = 0; i < 11; i++) {
        if (!isdigit((unsigned char)num[i])) {
            return 0;
        }
    }
    return 1;
}

int processEwallet(const char *method, int total, Payment *pay) {
    char mobile[30], prompt[60];
    int otp, entered, attempts;

    printf("\n🟰🟰🟰🟰🟰🟰🟰🟰🟰%s PAYMENT 🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰🟰\n", method);
    snprintf(prompt, sizeof(prompt), "Enter %s mobile number (09XXXXXXXXX): ", method);

    while (1) {
        readLine(prompt, mobile, sizeof(mobile));
        if (isValidMobile(mobile)) {
            break;
        }
        printf("Invalid mobile number!\n");
    }
    strcpy(pay->mobile, mobile);

    otp = 100000 + rand() % 900000;
    loading("Sending OTP");
    printf("Your %s OTP is: %d\n", method, otp);

    for (attempts = OTP_ATTEMPTS; attempts > 0; attempts--) {
        if (readInt("Enter OTP: ", &entered) && entered == otp) {
            break;
        }
        printf("Wrong OTP! Attempts left: %d\n", attempts - 1);
    }

    if (attempts == 0) {
        return 0;
    }

    printf("\nPaying %d using %s", total, method);
    loading("");
    printf("Payment successful!\n");

    pay->refNo = (long)(time(NULL) % 1000000000L);
    printf("Reference No.: %09ld\n", pay->refNo);

    return 1;
}

void askPayment(int total, Payment *pay) {
    int choice;

    while (1) {
        printf("\nTotal to pay: %d\n", total);
        printf("PAYMENT METHOD\n");
        printf("1. Cash on Delivery\n");
        printf("2. GCash\n");
        printf("3. PayMaya\n");

        if (!readInt("Choose (1-3): ", &choice)) {
            printf("Please enter a number only!\n");
            continue;
        }

        pay->ewallet = 0;
        pay->refNo = 0;
        pay->mobile[0] = '\0';

        if (choice == 1) {
            strcpy(pay->method, "Cash on Delivery");
            printf("\nPlease prepare %d for payment upon delivery.\n", total);
            return;
        }

        if (choice == 2 || choice == 3) {
            const char *method = (choice == 2) ? "GCash" : "PayMaya";
            strcpy(pay->method, method);

            if (processEwallet(method, total, pay)) {
                pay->ewallet = 1;
                return;
            }
            printf("\nPayment failed. Please choose a payment method again.\n");
            continue;
        }

        printf("Invalid choice!\n");
    }
}

#endif
