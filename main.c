
#include <stdio.h>
#include <string.h>
#include <time.h>

struct Account {
    int accountNumber;
    char name[50];
    float balance;
};

struct Transaction {
    int accountNumber;
    char type[15];
    float amount;
    time_t dateTime;
};

// Check duplicate account number
int accountExists(int number) {
    struct Account a;
    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL)
        return 0;

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accountNumber == number) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Record transaction
void recordTransaction(int number, const char type[], float amount) {
    struct Transaction t;

    t.accountNumber = number;
    strcpy(t.type, type);
    t.amount = amount;
    time(&t.dateTime);

    FILE *fp = fopen("transactions.dat", "ab");

    if (fp == NULL) {
        printf("Unable to save transaction history!\n");
        return;
    }

    fwrite(&t, sizeof(t), 1, fp);
    fclose(fp);
}

// Create account
void createAccount() {
    struct Account a;

    printf("\nEnter Account Number: ");
    scanf("%d", &a.accountNumber);

    if (a.accountNumber <= 0) {
        printf("Invalid account number!\n");
        return;
    }

    if (accountExists(a.accountNumber)) {
        printf("Account already exists!\n");
        return;
    }

    printf("Enter Customer Name: ");
    scanf(" %49[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    if (a.balance < 0) {
        printf("Invalid balance!\n");
        return;
    }

    FILE *fp = fopen("accounts.dat", "ab");

    if (fp == NULL) {
        printf("File error!\n");
        return;
    }

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

// View all accounts
void viewAccounts() {
    struct Account a;
    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("\n===== ALL ACCOUNTS =====\n");

    while (fread(&a, sizeof(a), 1, fp)) {
        printf("\nAccount Number: %d", a.accountNumber);
        printf("\nCustomer Name: %s", a.name);
        printf("\nBalance: %.2f\n", a.balance);
    }

    fclose(fp);
}

// Search account
void searchAccount() {
    struct Account a;
    int number, found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accountNumber == number) {
            printf("\nAccount Found!\n");
            printf("Name: %s\n", a.name);
            printf("Balance: %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found!\n");
}

// Deposit money
void depositMoney() {
    struct Account a;
    int number, found = 0;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    FILE *fp = fopen("accounts.dat", "rb+");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accountNumber == number) {
            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            if (amount <= 0) {
                printf("Invalid amount!\n");
            } else {
                a.balance += amount;

                fseek(fp, -(long)sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);

                recordTransaction(number, "Deposit", amount);

                printf("Deposit successful!\n");
                printf("New Balance: %.2f\n", a.balance);
            }

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found!\n");
}

// Withdraw money
void withdrawMoney() {
    struct Account a;
    int number, found = 0;
    float amount;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    FILE *fp = fopen("accounts.dat", "rb+");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accountNumber == number) {
            printf("Enter Withdrawal Amount: ");
            scanf("%f", &amount);

            if (amount <= 0) {
                printf("Invalid amount!\n");
            } else if (amount > a.balance) {
                printf("Insufficient balance!\n");
            } else {
                a.balance -= amount;

                fseek(fp, -(long)sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);

                recordTransaction(number, "Withdrawal", amount);

                printf("Withdrawal successful!\n");
                printf("Remaining Balance: %.2f\n", a.balance);
            }

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found!\n");
}

// Check balance
void checkBalance() {
    struct Account a;
    int number, found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &number);

    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accountNumber == number) {
            printf("Available Balance: %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account not found!\n");
}

// Delete account
void deleteAccount() {
    struct Account a;
    int number, found = 0;

    printf("Enter Account Number to Delete: ");
    scanf("%d", &number);

    FILE *fp = fopen("accounts.dat", "rb");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    FILE *temp = fopen("temp.dat", "wb");

    if (temp == NULL) {
        fclose(fp);
        printf("Unable to create temporary file!\n");
        return;
    }

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accountNumber == number) {
            found = 1;
        } else {
            fwrite(&a, sizeof(a), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        if (remove("accounts.dat") != 0) {
            printf("Unable to delete old account file!\n");
            return;
        }

        if (rename("temp.dat", "accounts.dat") != 0) {
            printf("Unable to rename temporary file!\n");
            return;
        }

        printf("Account deleted successfully!\n");
    } else {
        remove("temp.dat");
        printf("Account not found!\n");
    }
}

// View transaction history
void viewTransactions() {
    struct Transaction t;
    int number, found = 0;
    char date[30];

    printf("Enter Account Number: ");
    scanf("%d", &number);

    FILE *fp = fopen("transactions.dat", "rb");

    if (fp == NULL) {
        printf("No transaction history found!\n");
        return;
    }

    printf("\n===== TRANSACTION HISTORY =====\n");

    while (fread(&t, sizeof(t), 1, fp)) {
        if (t.accountNumber == number) {
            struct tm *timeInfo = localtime(&t.dateTime);

            if (timeInfo != NULL) {
                strftime(date, sizeof(date),
                         "%d-%m-%Y %H:%M:%S", timeInfo);

                printf("\nTransaction: %s\n", t.type);
                printf("Amount: %.2f\n", t.amount);
                printf("Date: %s\n", date);
            }

            found = 1;
        }
    }

    fclose(fp);

    if (!found)
        printf("No transactions found for this account!\n");
}

// Main function
int main() {
    int choice;

    do {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. View All Accounts\n");
        printf("3. Search Account\n");
        printf("4. Deposit Money\n");
        printf("5. Withdraw Money\n");
        printf("6. Check Balance\n");
        printf("7. Delete Account\n");
        printf("8. View Transaction History\n");
        printf("9. Exit\n");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                viewAccounts();
                break;

            case 3:
                searchAccount();
                break;

            case 4:
                depositMoney();
                break;

            case 5:
                withdrawMoney();
                break;

            case 6:
                checkBalance();
                break;

            case 7:
                deleteAccount();
                break;

            case 8:
                viewTransactions();
                break;

            case 9:
                printf("Thank you for using Bank Management System!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 9);

    return 0;
}
