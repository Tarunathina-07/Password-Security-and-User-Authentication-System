#include <stdio.h>
#include "security.h"

int main(void) {
    int choice;

    do {
        printf("\n====================================\n");
        printf(" PASSWORD SECURITY & AUTHENTICATION\n");
        printf("====================================\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Change password\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        switch (choice) {
            case 1: register_user(); break;
            case 2: login_user(); break;
            case 3: change_password(); break;
            case 4: printf("Thank you for using the system.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);

    return 0;
}
