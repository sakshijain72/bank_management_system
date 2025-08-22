#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int acc_no;
    char name[50];
    float balance;
};

FILE *fp;

// Function to create a new account
void createAccount() {
    struct Account acc;
    fp = fopen("bank.dat", "ab"); // append in binary mode
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    printf("\nEnter Account Number: ");
    scanf("%d", &acc.acc_no);
    printf("Enter Account Holder Name: ");
    getchar(); // to consume newline
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = 0; // remove newline
    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("✅ Account created successfully!\n");
}

// Function to deposit money
void depositMoney() {
    int accNo, found = 0;
    float amount;
    struct Account acc;

    fp = fopen("bank.dat", "rb+");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }
    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);
    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.acc_no == accNo) {
            acc.balance += amount;
            fseek(fp, -(long)sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);
            printf("✅ Deposit successful! New Balance: %.2f\n", acc.balance);
            found = 1;
            break;
        }
    }
    if (!found) printf("❌ Account not found!\n");
    fclose(fp);
}

// Function to withdraw money
void withdrawMoney() {
    int accNo, found = 0;
    float amount;
    struct Account acc;

    fp = fopen("bank.dat", "rb+");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }
    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);
    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.acc_no == accNo) {
            if (acc.balance >= amount) {
                acc.balance -= amount;
                fseek(fp, -(long)sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);
                printf("✅ Withdrawal successful! Remaining Balance: %.2f\n", acc.balance);
            } else {
                printf("❌ Insufficient Balance!\n");
            }
            found = 1;
            break;
        }
    }
    if (!found) printf("❌ Account not found!\n");
    fclose(fp);
}

// Function to check balance
void checkBalance() {
    int accNo, found = 0;
    struct Account acc;

    fp = fopen("bank.dat", "rb");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }
    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.acc_no == accNo) {
            printf("✅ Account Holder: %s\nBalance: %.2f\n", acc.name, acc.balance);
            found = 1;
            break;
        }
    }
    if (!found) printf("❌ Account not found!\n");
    fclose(fp);
}

// Function to display all accounts
void displayAccounts() {
    struct Account acc;
    fp = fopen("bank.dat", "rb");
    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }
    printf("\n===== All Accounts =====\n");
    while (fread(&acc, sizeof(acc), 1, fp)) {
        printf("Account No: %d | Name: %s | Balance: %.2f\n", acc.acc_no, acc.name, acc.balance);
    }
    fclose(fp);
}

int main() {
    int choice;
    do {
        printf("\n===== Bank Management System =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Display All Accounts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAccounts(); break;
            case 6: printf("Exiting... Thank you!\n"); break;
            default: printf("Invalid choice! Try again.\n");
        }
    } while (choice != 6);

    return 0;
}
