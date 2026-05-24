#include <stdio.h>
#include <stdlib.h>


struct BankAccount {
    int accNo;
    char name[50];
    float balance;
};


void createAccount();
void deposit();
void withdraw();
void balanceEnquiry();

int main() {
    int choice;

    while(1) {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                createAccount();
                break;

            case 2:
                deposit();
                break;

            case 3:
                withdraw();
                break;

            case 4:
                balanceEnquiry();
                break;

            case 5:
                printf("Thank you for using the system.\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}


void createAccount() {
    struct BankAccount acc;

    FILE *fp = fopen("bank.dat", "ab");

    if(fp == NULL) {
        printf("File cannot be opened.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);

    fclose(fp);

    printf("Account created successfully!\n");
}


void deposit() {
    int accNo, found = 0;
    float amount;

    struct BankAccount acc;

    FILE *fp = fopen("bank.dat", "rb+");

    if(fp == NULL) {
        printf("File not found.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Deposit Amount: ");
    scanf("%f", &amount);

    while(fread(&acc, sizeof(acc), 1, fp)) {
        if(acc.accNo == accNo) {
            acc.balance += amount;

            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);

            printf("Amount deposited successfully.\n");
            printf("Updated Balance = %.2f\n", acc.balance);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Account not found.\n");

    fclose(fp);
}


void withdraw() {
    int accNo, found = 0;
    float amount;

    struct BankAccount acc;

    FILE *fp = fopen("bank.dat", "rb+");

    if(fp == NULL) {
        printf("File not found.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Withdrawal Amount: ");
    scanf("%f", &amount);

    while(fread(&acc, sizeof(acc), 1, fp)) {
        if(acc.accNo == accNo) {

            if(acc.balance >= amount) {
                acc.balance -= amount;

                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);

                printf("Withdrawal successful.\n");
                printf("Remaining Balance = %.2f\n", acc.balance);
            }
            else {
                printf("Insufficient Balance.\n");
            }

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Account not found.\n");

    fclose(fp);
}


void balanceEnquiry() {
    int accNo, found = 0;

    struct BankAccount acc;

    FILE *fp = fopen("bank.dat", "rb");

    if(fp == NULL) {
        printf("File not found.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    while(fread(&acc, sizeof(acc), 1, fp)) {
        if(acc.accNo == accNo) {
            printf("\nAccount Number : %d\n", acc.accNo);
            printf("Account Holder : %s\n", acc.name);
            printf("Current Balance: %.2f\n", acc.balance);

            found = 1;
            break;
        }
    }

    if(!found)
        printf("Account not found.\n");

    fclose(fp);
}