#include "order.h"
#include "payment.h"
#include "receipt.h"

int main(void) {
    int option;

    srand((unsigned)time(NULL));

    while (1) {
        printf("🟰🟰🟰🟰 EUGENE'S FOOD ORDERING 🟰🟰🟰🟰\n");
        printf("\n\t1. New Order\n");
        printf("\t2. View Order History\n");
        printf("\t3. Exit\n");

        if (!readInt("\tChoose (1-3): ", &option)) {
            printf("Enter a number only.\n");
            continue;
        }

        if (option == 1) {

            Item food[MENU_SIZE] = {
                {"Footlong", 1, {{"Regular", 98, 0}}},
                {"Burger", 1, {{"Regular", 50, 0}}},
                {"Pizza", 3, {{"Medium", 150, 0}, {"Large", 250, 0}, {"Family", 350, 0}}},
                {"Fries", 3, {{"Medium", 40, 0}, {"Large", 50, 0}, {"Family", 90, 0}}},
                {"Pancit Canton", 1, {{"Regular", 25, 0}}}
            };
            Item drink[MENU_SIZE] = {
                {"Coca-cola", 3, {{"Small", 15, 0}, {"1.0L", 50, 0}, {"1.5L", 80, 0}}},
                {"Sprite", 3, {{"Small", 15, 0}, {"1.0L", 50, 0}, {"1.5L", 80, 0}}},
                {"Royal", 3, {{"Small", 15, 0}, {"1.0L", 50, 0}, {"1.5L", 80, 0}}},
                {"C2", 2, {{"Small", 20, 0}, {"1.0L", 55, 0}}},
                {"Water Bottle", 4, {{"330mL", 10, 0}, {"350mL", 15, 0}, {"500mL", 20, 0}, {"1L", 25, 0}}}
            };
            char answer[10];
            Payment pay;
            int total;

            takeOrder("FOOD MENU", food, MENU_SIZE);

            do {
                readLine("\nWould you like to add drinks? (Yes/No): ", answer, sizeof(answer));
                for (int i = 0; answer[i] != '\0'; i++) {
                    answer[i] = (char)tolower((unsigned char)answer[i]);
                }

                if (strcmp(answer, "yes") == 0) {
                    takeOrder("DRINK MENU", drink, MENU_SIZE);
                } else if (strcmp(answer, "no") != 0) {
                    printf("Please enter Yes or No only.\n");
                }
            } while (strcmp(answer, "yes") != 0 && strcmp(answer, "no") != 0);

            if (!hasItems(food, MENU_SIZE) && !hasItems(drink, MENU_SIZE)) {
                printf("\nNo items ordered. Order cancelled.\n");
                continue;
            }

            total = calcTotal(food, MENU_SIZE) + calcTotal(drink, MENU_SIZE);
            askPayment(total, &pay);

            printReceipt(stdout, food, drink, total, &pay);
            saveReceipt(food, drink, total, &pay);

        } else if (option == 2) {
            viewHistory();
        } else if (option == 3) {
            printf("Thank you! Goodbye.\n");
            break;
        } else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}