#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>

// Structure to hold account details
typedef struct {
    int age;
    char sname[100];
    char mname[100];
} AccountDetails;

// Function to remove the newline character from a string if present
void removeNewline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

// Function to ask user if they want to open an account and get the requirement (savings/current)
char* newacc(void) {
    static char requirement[100];
    char input[20];
    while (1) {
        printf("Are you interested to open account (Yes/No): ");
        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;
        removeNewline(input);
        if (strcasecmp(input, "yes") == 0) {
            printf("\nYou want to open savings or current account \n");
            printf("\nEnter Your requirement here: ");
            if (fgets(requirement, sizeof(requirement), stdin) == NULL)
                continue;
            removeNewline(requirement);
            return requirement;
        } else {
            printf("Please Enter the vaild input\n");
        }
    }
}

// Function to print message if age is not eligible for new account
void noage(void) {
    printf("\nSorry Your not eligible for new account!.....\n");
}

// Function to ask for user details and check eligibility based on age
AccountDetails details(void) {
    AccountDetails ad;
    // Get surname
    printf("Enter Your surname : ");
    if(fgets(ad.sname, sizeof(ad.sname), stdin))
        removeNewline(ad.sname);
    // Get middle name
    printf("Enter Your Middle name: ");
    if(fgets(ad.mname, sizeof(ad.mname), stdin))
        removeNewline(ad.mname);
    // Thank you message with combined names
    printf("\nThanks for providing your details\n%s %s sir..\n", ad.sname, ad.mname);
    printf("\n");
    
    while (1) {
        int born = 0;
        printf("Enter your Year You born on : ");
        if (scanf("%d", &born) != 1) {
            // Clear invalid input
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n'); // Clear newline
        // Get current year
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        int current_year = tm_info->tm_year + 1900;
        ad.age = current_year - born;
        if (ad.age <= 17) {
            printf("\nYour not eligible to open account..\n");
            return ad; // Ineligible, age remains <=17
        } else {
            printf("\nYour are eligible to open account...\n");
            sleep(1);
            printf(".....Read The Terms and conditions .....\n");
            sleep(1);
            printf("\n>We are providing some Benefits for new \n  Bank opening customer in UNION BANK OF INDIA \n");
            sleep(1);
            printf("\n>We provide both (Savings/current) accounts\n");
            sleep(1);
            printf("\n>We providing 1000 rupees instantly in Your \n            account on savings accounts only\n");
            sleep(1);
            printf("\n>We some more benefits on savings only\n");
            return ad;
        }
    }
}

// Function to get a valid 10-digit phone number from the user
char* num(void) {
    static char phone[20];
    while (1) {
        printf("\nPlease Enter Your phone number (+91): ");
        if (fgets(phone, sizeof(phone), stdin) == NULL)
            continue;
        removeNewline(phone);
        int valid = 1;
        if (strlen(phone) != 10) {
            valid = 0;
        } else {
            for (int i = 0; phone[i] != '\0'; i++) {
                if (!isdigit(phone[i])) {
                    valid = 0;
                    break;
                }
            }
        }
        if (valid)
            return phone;
        else
            printf("\nEnter the vaild 10 digit number : \n");
    }
}

// Function to generate a random OTP between 1000 and 10000 (inclusive)
int generate(void) {
    int g = (rand() % 9001) + 1000;
    printf("%d\n", g);
    return g;
}

// Function to perform deposit and withdrawal operations
void deposit(void) {
    int add;
    printf("How much amount you want to deposit : ");
    scanf("%d", &add);
    while(getchar() != '\n');
    int amount = 1000;
    int amount2 = amount + add;
    printf("Amount processing!....\n");
    sleep(2);
    printf("The available amount is: %d\n", amount2);
    int draw, draw1;
    while (1) {
        printf("You want to withdraw amount: ");
        if (scanf("%d", &draw) != 1) {
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');
        if (draw <= amount2) {
            draw1 = amount2 - draw;
            printf("Your amount is processing please wait!......\n");
            sleep(2);
            printf("The available amount in your account is %d\n", draw1);
            break;
        } else {
            printf("You entered withdraw amount is greater than actual amount %d\n", draw);
        }
    }
    char value[10];
    printf("You want to deposit again (yes/no): ");
    if(fgets(value, sizeof(value), stdin) == NULL)
        value[0] = '\0';
    removeNewline(value);
    if (strcasecmp(value, "yes") == 0) {
        int value1;
        printf("How much amount you want to add in your account: ");
        scanf("%d", &value1);
        while(getchar() != '\n');
        printf("Please wait amount is adding!..............\n");
        sleep(2);
        draw1 = draw1 + value1;
        printf("The balance in your account is %d\n", draw1);
        printf("Thanks for visiting UNION BANK OF INDIA!........\n");
    } else {
        printf("Thanks for visiting UNION BANK OF INDIA!..........\n");
        printf("It is created by BADUGU VENKATA GANESH .........");
    }
}

// Function to check balance by verifying OTP and optionally performing a deposit
void balance(void) {
    int g = generate();
    while (1) {
        int Otp;
        printf("Enter the OTP: ");
        if (scanf("%d", &Otp) != 1) {
            while(getchar() != '\n');
            continue;
        }
        while(getchar() != '\n');
        if (g == Otp) {
            int amount = 1000;
            printf("Your current balance is %d\n", amount);
            printf("\n");
            char i[10];
            printf("You want to deposit amount (yes/no): ");
            if (fgets(i, sizeof(i), stdin) == NULL)
                i[0] = '\0';
            removeNewline(i);
            if (strcasecmp(i, "yes") == 0) {
                deposit();
            }
            break;
        } else {
            printf("Please enter vaild  OTP .....\n");
        }
    }
}

int main(void) {
    srand(time(NULL)); // Seed the random number generator
    printf(".......Welcome to Union Bank of India !.......\n\n");
    AccountDetails details_info = details();
    
    if (details_info.age >= 18) {
        char* sav = newacc();
        // The variable 'sav' can be used as needed; here it captures the account type requirement.
        char* number = num();
        while (1) {
            int g = generate(); // OTP generation
            printf("OTP is successfully sent to this number \n: %s\n", number);
            int n;
            printf("Enter the OTP : ");
            if (scanf("%d", &n) != 1) {
                while(getchar() != '\n');
                continue;
            }
            while(getchar() != '\n');
            if (n == g) {
                printf("OTP Processing.......... \n");
                sleep(1);
                printf("You entered correct OTP \n");
                printf("\n Mr. %s %s Your bank account is \nsuccessfully created....\n", details_info.sname, details_info.mname);
                printf("\n We added 1000 rupees in your savings account\n");
                char check[10];
                printf("You want to check balance (yes/no): ");
                if (fgets(check, sizeof(check), stdin) == NULL)
                    check[0] = '\0';
                removeNewline(check);
                if (strcasecmp(check, "yes") == 0) {
                    balance();
                }
                break;
            } else {
                printf("OOPS! You entered wrong OTP\n");
                while (1) {
                    char j[10];
                    printf("You want to Reenter or Exit : ");
                    if (fgets(j, sizeof(j), stdin) == NULL)
                        continue;
                    removeNewline(j);
                    if (strcasecmp(j, "exit") == 0) {
                        printf("Thank You have a nice day!....\n");
                        goto end;
                    } else if (strcasecmp(j, "reenter") == 0) {
                        printf("Plese reenter again!.....\n");
                        break;
                    } else {
                        printf("Enter the vaild input....\n");
                    }
                }
            }
        }
    } else {
        noage();
    }
end:
    return 0;
}
