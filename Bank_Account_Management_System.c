#include<stdio.h>
struct Account
{
int acn,active;
char name[50];
float amount;
};

void addBook()
{
    struct Account b;

    printf("Account No: ");
    scanf("%d", &b.acn);

    printf("Enter Name: ");
    scanf(" %49[^\n]", b.name);

    printf("Enter Amount to be added: ");
    scanf("%f", &b.amount);

    // Set account status as Active by default
    b.active = 1;

    FILE *fp = fopen("books.dat", "ab");

    if (fp == NULL) {
        printf("Cannot open file\n");
        return;
    }

    fwrite(&b, sizeof(b), 1, fp);

    fclose(fp);

    printf("\nAccount opened successfully!");
    printf("\nAccount Status: Active\n");
}
void showBooks()
{
    struct Account b;
    int count = 0;

    FILE *fp = fopen("books.dat", "rb");

    if (fp == NULL) {
        printf("No records found\n");
        return;
    }

    printf("\n");
    printf("---------------------------------------------------------------\n");
    printf("%-10s %-25s %-12s %-12s\n",
           "AC NO", "NAME", "BALANCE", "STATUS");
    printf("---------------------------------------------------------------\n");

    while (fread(&b, sizeof(b), 1, fp) == 1) {

        printf("%-10d %-25s %-12.2f %-12s\n",
               b.acn,
               b.name,
               b.amount,
               b.active ? "Active" : "Inactive");

        count++;
    }

    printf("---------------------------------------------------------------\n");

    if (count == 0)
        printf("No records found\n");

    fclose(fp);
}
void deleteAccount(int accNo)
{
    struct Account b;
    FILE *fp, *temp;

    fp = fopen("books.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File error\n");

        if (fp != NULL)
            fclose(fp);
        if (temp != NULL)
            fclose(temp);

        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.acn != accNo) {
            fwrite(&b, sizeof(b), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    remove("books.dat");
    rename("temp.dat", "books.dat");

    printf("Account deleted permanently\n");
}
void updateAccount()
{
    struct Account b;
    int accNo, option, found = 0;
    float value;
    char choice;

    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) {
        while (getchar() != '\n');
        printf("Invalid number\n");
        return;
    }

    FILE *fp = fopen("books.dat", "rb+");

    if (fp == NULL) {
        printf("No records found\n");
        return;
    }

    while (fread(&b, sizeof(b), 1, fp) == 1) {

        if (b.acn != accNo)
            continue;

        found = 1;

        if (b.active == 0) {

    printf("\nThis account is currently deactivated.");
    printf("\nDo you want to activate this account?");
    printf("\n1. Yes");
    printf("\n2. No");
    printf("\nEnter choice: ");

    scanf("%d", &option);

    if (option == 1) {

        b.active = 1;

        fseek(fp, -(long)sizeof(b), SEEK_CUR);
        fwrite(&b, sizeof(b), 1, fp);

        printf("\nAccount activated successfully!\n");

    }
    else {
        printf("\nAccount remains deactivated.\n");
    }

    break;
}

        do {
            printf("\nName: %s  Balance: %.2f\n", b.name, b.amount);

            printf("\n1.Name");
            printf("\n2.Deposit");
            printf("\n3.Withdraw");
            printf("\n4.Deactivate");
            printf("\n5.Save and back");
            printf("\nEnter choice: ");

            if (scanf("%d", &option) != 1) {
                while (getchar() != '\n');
                option = 0;
            }

            if (option == 1) {

                printf("New name: ");
                scanf(" %49[^\n]", b.name);

            } else if (option == 2 || option == 3) {

                printf("Amount: ");

                if (scanf("%f", &value) != 1 || value <= 0) {
                    while (getchar() != '\n');
                    printf("Invalid amount\n");
                }
                else if (option == 2) {
                    b.amount += value;
                    printf("Amount deposited\n");
                }
                else if (value <= b.amount) {
                    b.amount -= value;
                    printf("Amount withdrawn\n");
                }
                else {
                    printf("Not enough balance\n");
                }

            } else if (option == 4) {

                printf("\nDid you want to delete your account");
                printf("\nor just deactivate?");

                printf("\n1. Delete account");
                printf("\n2. Just deactivate");
                printf("\nEnter choice: ");

                scanf("%d", &choice);

                if (choice == 1) {

                    fclose(fp);
                    deleteAccount(accNo);
                    return;

                } else if (choice == 2) {

                    b.active = 0;
                    printf("Account deactivated\n");
                    option = 5;

                } else {
                    printf("Invalid choice\n");
                }

            } else if (option != 5) {

                printf("Invalid choice\n");
            }

        } while (option != 5);

        fseek(fp, -(long)sizeof(b), SEEK_CUR);
        fwrite(&b, sizeof(b), 1, fp);

        printf("Record saved\n");
        break;
    }

    fclose(fp);

    if (!found)
        printf("Account not found\n");
}

int main()
{
    int ch;
    printf("---------------------------------------------------");
    printf("\n                      WELCOME                       ");
    printf("\n                      BIT BANK                       ");
    do {
    printf("\n1.Add 2.Show 3.Update 4.Exit: ");
    scanf("%d", &ch);
    switch (ch) {
        case 1: addBook(); break;
        case 2: showBooks(); break;
        case 3: updateAccount(); break;
    }
    } while (ch != 4);
    printf("\n                   THANK YOU                       ");
    printf("\n---------------------------------------------------");


}
