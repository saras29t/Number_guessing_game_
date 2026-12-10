#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int countDigits(int number)
{
    int count = 0;

    while (number != 0)
    {
        number = number / 10;
        count++;
    }

    return count;
}

/* Find the first digit of number */
int firstDigit(int number)
{
    while (number >= 10)
    {
        number = number / 10;
    }

    return number;
}

void showInstructions()
{
    printf("\n========================================\n");
    printf("           GAME INSTRUCTIONS\n");
    printf("========================================\n");

    printf("1. Number will be generated according to difficulty.\n");
    printf("2. You will get limited attempts.\n");
    printf("3. Before every guess, digit hints will be given.\n");
    printf("4. You will know how many digits the number has.\n");
    printf("5. You will also know the starting digit.\n");
    printf("6. Invalid input will NOT count as an attempt.\n");
    printf("7. Higher/Lower hints will be provided.\n");
    printf("8. Guess the number to win the game.\n");
}

void playGame()
{
    int difficulty;
    int maxNumber;
    int maxAttempts;
    int secretNumber;
    int guess;
    int attempt = 1;
    int score;
    int digits;
    int startDigit;

    printf("\n========================================\n");
    printf("             DIFFICULTY\n");
    printf("========================================\n");

    printf("1. Easy   (1 - 100)   | 10 Attempts\n");
    printf("2. Medium (1 - 500)   | 5 Attempts\n");
    printf("3. Hard   (1 - 1000)  | 3 Attempts\n");

    printf("\nEnter your choice: ");
    scanf("%d", &difficulty);

    switch (difficulty)
    {
        case 1:
            maxNumber = 100;
            maxAttempts = 10;
            break;

        case 2:
            maxNumber = 500;
            maxAttempts = 5;
            break;

        case 3:
            maxNumber = 1000;
            maxAttempts = 3;
            break;

        default:
            printf("Invalid difficulty!\n");
            return;
    }

    secretNumber = (rand() % maxNumber) + 1;

    printf("\nYou selected difficulty level %d.\n", difficulty);
    printf("Number range: 1 - %d\n", maxNumber);
    printf("You have %d attempts.\n", maxAttempts);

    while (attempt <= maxAttempts)
    {
        digits = countDigits(secretNumber);

        /* Find starting digit */
        startDigit = firstDigit(secretNumber);

        printf("\n----------------------------------------\n");
        printf("Attempt %d of %d\n", attempt, maxAttempts);

        printf("\nHINT 1: The number has %d digit", digits);

        if (digits > 1)
            printf("s");

        printf(".\n");

        printf("HINT 2: The number starts with digit %d.\n",
               startDigit);

        printf("\nEnter your guess: ");
        scanf("%d", &guess);

        /* Check range */
        if (guess < 1 || guess > maxNumber)
        {
            printf("\nINVALID OPTION!\n");
            printf("Enter a number between 1 and %d.\n",
                   maxNumber);
            printf("Attempt NOT counted.\n");

            continue;
        }

        /* Check digit count */
        if (countDigits(guess) != digits)
        {
            printf("\nINVALID OPTION!\n");
            printf("Enter a %d-digit number.\n", digits);
            printf("Attempt NOT counted.\n");

            continue;
        }

        /* Correct guess */
        if (guess == secretNumber)
        {
            if (attempt == 1)
                score = 100;
            else if (attempt == 2)
                score = 90;
            else if (attempt == 3)
                score = 80;
            else if (attempt == 4)
                score = 70;
            else
                score = 60;

            printf("\n========================================\n");
            printf("               YOU WIN!\n");
            printf("========================================\n");

            printf("Correct Number : %d\n", secretNumber);
            printf("Attempts Used  : %d\n", attempt);
            printf("Your Score     : %d\n", score);

            return;
        }

        /* Higher / Lower hint */
        if (guess < secretNumber)
        {
            printf("\nHint: Try a HIGHER number.\n");
        }
        else
        {
            printf("\nHint: Try a LOWER number.\n");
        }

        attempt++;
    }

    printf("\n========================================\n");
    printf("              GAME OVER!\n");
    printf("========================================\n");

    printf("You used all %d attempts.\n", maxAttempts);
    printf("Correct Number was: %d\n", secretNumber);
}

int main()
{
    int choice;
    char playAgain;
    char name[50];

    srand(time(NULL));

    printf("========================================\n");
    printf("       NUMBER GUESSING GAME\n");
    printf("========================================\n");

    printf("Enter your name: ");
    scanf("%49s", name);

    printf("\nWelcome, %s!\n", name);

    do
    {
        printf("\n========================================\n");
        printf("                MAIN MENU\n");
        printf("========================================\n");

        printf("1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                playGame();
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                printf("\nThank you for playing, %s!\n",
                       name);
                return 0;

            default:
                printf("\nInvalid choice!\n");
        }

        if (choice == 1)
        {
            printf("\nDo you want to play again? (Y/N): ");
            scanf(" %c", &playAgain);
        }
        else
        {
            playAgain = 'Y';
        }

    } while (playAgain == 'Y' || playAgain == 'y');

    printf("\nGoodbye, %s!\n", name);

    return 0;
}