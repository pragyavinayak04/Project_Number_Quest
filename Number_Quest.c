/*
 * ============================================================
 *  Number_Quest.c
 *  FOCP-I (C Programming) - Mini Project
 *  Game    : Number Quest - Guess the Secret Number
 *  Authors : Pragya Vinayak (Roll No. 26CSU087)
 *            Anica Arora    (Roll No. 26CSU119)
 *            Yashit SOni    (Roll No. 26CSU101)
 *  Section : C
 *
 *  Description:
 *  The computer picks a secret random number based on the chosen
 *  difficulty level. The player guesses the number within a
 *  limited number of attempts and gets "too high" / "too low"
 *  hints after every wrong guess. Scores are kept for the whole
 *  session (until the program is closed).
 *
 *  Compile : gcc -Wall Number_Quest.c -o number_quest
 *  Run     : ./number_quest        (Windows: number_quest.exe)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>   /* rand(), srand(), exit() */
#include <time.h>     /* time() - used to seed the random generator */

/* ---------- Difficulty settings (constants) ---------- */
#define EASY_MAX        50    /* Easy   : number between 1 and 50  */
#define EASY_ATTEMPTS   10    /*          10 attempts              */
#define EASY_POINTS     10    /*          score multiplier         */

#define MEDIUM_MAX      100   /* Medium : number between 1 and 100 */
#define MEDIUM_ATTEMPTS 7     /*          7 attempts               */
#define MEDIUM_POINTS   20    /*          score multiplier         */

#define HARD_MAX        500   /* Hard   : number between 1 and 500 */
#define HARD_ATTEMPTS   8     /*          8 attempts               */
#define HARD_POINTS     30    /*          score multiplier         */

/* ---------- Function prototypes ---------- */
void show_title(void);
void show_menu(void);
void show_instructions(void);
void show_session_score(int played, int won, int bestScore, int totalScore);
int  read_int(int *value);
int  get_menu_choice(int low, int high);
int  choose_difficulty(void);
int  generate_secret(int maxNumber);
int  calculate_score(int pointsPerAttempt, int attemptsLeft);
int  play_round(int level);

/* ============================================================
 *  main() - shows the menu repeatedly until the player exits.
 *  Session statistics are stored here and updated after every
 *  round, so the player can return to the menu and play again.
 * ============================================================ */
int main(void)
{
    int choice;
    int level;
    int roundScore;
    int gamesPlayed = 0;   /* number of rounds played in this session */
    int gamesWon    = 0;   /* number of rounds won                    */
    int bestScore   = 0;   /* highest score in a single round         */
    int totalScore  = 0;   /* sum of all round scores                 */

    /* Seed the random number generator ONCE, using the current time,
       so that the secret number is different every run. */
    srand((unsigned int) time(NULL));

    show_title();

    do
    {
        show_menu();
        choice = get_menu_choice(1, 4);

        switch (choice)
        {
            case 1:   /* Play Game */
                level = choose_difficulty();
                if (level != 4)          /* 4 = back to main menu */
                {
                    roundScore = play_round(level);
                    gamesPlayed++;
                    if (roundScore > 0)  /* a win always scores > 0 */
                    {
                        gamesWon++;
                        totalScore += roundScore;
                        if (roundScore > bestScore)
                        {
                            bestScore = roundScore;
                        }
                    }
                }
                break;

            case 2:   /* Instructions */
                show_instructions();
                break;

            case 3:   /* View Session Score */
                show_session_score(gamesPlayed, gamesWon, bestScore, totalScore);
                break;

            case 4:   /* Exit */
                printf("\n  Thanks for playing Number Quest!\n");
                printf("  Final session score: %d points\n", totalScore);
                printf("  Goodbye!\n\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

/* ============================================================
 *  show_title() - prints the game banner
 * ============================================================ */
void show_title(void)
{
    printf("\n");
    printf("  +--------------------------------------------------------+\n");
    printf("  |                                                        |\n");
    printf("  |                N U M B E R   Q U E S T                 |\n");
    printf("  |                Guess the Secret Number                 |\n");
    printf("  |                                                        |\n");
    printf("  |            FOCP-I Mini Project | Section C             |\n");
    printf("  |                                                        |\n");
    printf("  +--------------------------------------------------------+\n");
}

/* ============================================================
 *  show_menu() - prints the main menu
 * ============================================================ */
void show_menu(void)
{
    printf("\n  ==================== MAIN MENU ====================\n");
    printf("     1. Play Game\n");
    printf("     2. Instructions\n");
    printf("     3. View Session Score\n");
    printf("     4. Exit\n");
    printf("  ===================================================\n");
}

/* ============================================================
 *  show_instructions() - explains how to play and how the
 *  score is calculated
 * ============================================================ */
void show_instructions(void)
{
    printf("\n  ================== INSTRUCTIONS ===================\n");
    printf("  1. Choose Play Game and select a difficulty level.\n");
    printf("  2. The computer thinks of a secret number.\n");
    printf("  3. Type your guess and press Enter.\n");
    printf("  4. After each wrong guess you get a hint: your guess\n");
    printf("     was too HIGH or too LOW.\n");
    printf("  5. Find the number before your attempts run out!\n");
    printf("\n  Difficulty levels:\n");
    printf("     Easy   : number 1-%d,  %d attempts (x%d points)\n",
           EASY_MAX, EASY_ATTEMPTS, EASY_POINTS);
    printf("     Medium : number 1-%d, %d attempts (x%d points)\n",
           MEDIUM_MAX, MEDIUM_ATTEMPTS, MEDIUM_POINTS);
    printf("     Hard   : number 1-%d, %d attempts (x%d points)\n",
           HARD_MAX, HARD_ATTEMPTS, HARD_POINTS);
    printf("\n  Scoring:\n");
    printf("     Score = (attempts left + 1) x difficulty points\n");
    printf("     The fewer guesses you use, the higher your score.\n");
    printf("     A lost round scores 0.\n");
    printf("\n  Note: an invalid entry (letters, symbols or a number\n");
    printf("  outside the range) does NOT use up an attempt.\n");
    printf("  ===================================================\n");
}

/* ============================================================
 *  show_session_score() - prints the statistics of this session
 * ============================================================ */
void show_session_score(int played, int won, int bestScore, int totalScore)
{
    printf("\n  ================== SESSION SCORE ==================\n");
    printf("     Rounds played : %d\n", played);
    printf("     Rounds won    : %d\n", won);
    printf("     Rounds lost   : %d\n", played - won);
    printf("     Best round    : %d points\n", bestScore);
    printf("     Total score   : %d points\n", totalScore);
    printf("  ===================================================\n");
}

/* ============================================================
 *  read_int() - safely reads ONE whole number from the keyboard.
 *
 *  Returns 1 if the player typed a valid whole number (stored in
 *  *value), otherwise returns 0. Input such as "abc", "5x" or an
 *  empty line is rejected. The rest of the input line is always
 *  discarded so that wrong input cannot cause an endless loop.
 * ============================================================ */
int read_int(int *value)
{
    int result;
    int ch;
    int extra = 0;   /* becomes 1 if there are extra characters like "5x" */

    result = scanf("%d", value);

    if (result == EOF)   /* input stream closed (e.g. Ctrl+D): quit safely */
    {
        printf("\n  Input ended. Exiting the program.\n");
        exit(0);
    }

    /* Read and throw away everything left on the line */
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        if (ch != ' ' && ch != '\t' && ch != '\r')
        {
            extra = 1;
        }
    }

    if (result != 1 || extra == 1)
    {
        return 0;   /* invalid input */
    }
    return 1;       /* valid input */
}

/* ============================================================
 *  get_menu_choice() - keeps asking until the player enters a
 *  whole number between low and high (inclusive).
 * ============================================================ */
int get_menu_choice(int low, int high)
{
    int choice;

    while (1)
    {
        printf("\n  Enter your choice (%d-%d): ", low, high);

        if (read_int(&choice) == 0)
        {
            printf("  Invalid input! Please enter a number, not letters or symbols.\n");
        }
        else if (choice < low || choice > high)
        {
            printf("  Invalid choice! Please pick a number from %d to %d.\n", low, high);
        }
        else
        {
            return choice;
        }
    }
}

/* ============================================================
 *  choose_difficulty() - shows the difficulty menu.
 *  Returns 1 (Easy), 2 (Medium), 3 (Hard) or 4 (Back).
 * ============================================================ */
int choose_difficulty(void)
{
    printf("\n  ============== SELECT DIFFICULTY LEVEL ==============\n");
    printf("     1. Easy    (number 1-%d,  %d attempts)\n", EASY_MAX, EASY_ATTEMPTS);
    printf("     2. Medium  (number 1-%d, %d attempts)\n", MEDIUM_MAX, MEDIUM_ATTEMPTS);
    printf("     3. Hard    (number 1-%d, %d attempts)\n", HARD_MAX, HARD_ATTEMPTS);
    printf("     4. Back to Main Menu\n");
    printf("  =====================================================\n");
    return get_menu_choice(1, 4);
}

/* ============================================================
 *  generate_secret() - returns a random number from 1 to maxNumber
 * ============================================================ */
int generate_secret(int maxNumber)
{
    return rand() % maxNumber + 1;
}

/* ============================================================
 *  calculate_score() - score for a WON round.
 *  Score = (attempts left + 1) x points of the difficulty level.
 *  Example: Medium, won with 4 attempts left -> (4 + 1) x 20 = 100
 * ============================================================ */
int calculate_score(int pointsPerAttempt, int attemptsLeft)
{
    return (attemptsLeft + 1) * pointsPerAttempt;
}

/* ============================================================
 *  play_round() - plays ONE complete round at the given level.
 *  Returns the score earned (0 if the player lost).
 * ============================================================ */
int play_round(int level)
{
    int maxNumber;        /* largest possible secret number */
    int maxAttempts;      /* attempts allowed               */
    int points;           /* score multiplier of this level */
    int secret;           /* the number the player must find */
    int guess;
    int attemptsUsed = 0;
    int attemptsLeft;
    int low  = 1;         /* smallest number still possible  */
    int high;             /* largest number still possible   */
    int score;

    /* Set the rules according to the chosen difficulty level */
    switch (level)
    {
        case 1:
            maxNumber = EASY_MAX;   maxAttempts = EASY_ATTEMPTS;   points = EASY_POINTS;
            printf("\n  >>> EASY level: guess a number from 1 to %d (%d attempts)\n",
                   maxNumber, maxAttempts);
            break;
        case 2:
            maxNumber = MEDIUM_MAX; maxAttempts = MEDIUM_ATTEMPTS; points = MEDIUM_POINTS;
            printf("\n  >>> MEDIUM level: guess a number from 1 to %d (%d attempts)\n",
                   maxNumber, maxAttempts);
            break;
        default:
            maxNumber = HARD_MAX;   maxAttempts = HARD_ATTEMPTS;   points = HARD_POINTS;
            printf("\n  >>> HARD level: guess a number from 1 to %d (%d attempts)\n",
                   maxNumber, maxAttempts);
            break;
    }

    secret = generate_secret(maxNumber);
    high = maxNumber;
    printf("  I have picked a secret number. Good luck!\n");

    /* Main guessing loop: runs until attempts are over or the number is found */
    while (attemptsUsed < maxAttempts)
    {
        printf("\n  Attempt %d of %d - Enter your guess (1-%d): ",
               attemptsUsed + 1, maxAttempts, maxNumber);

        /* Input validation 1: must be a whole number */
        if (read_int(&guess) == 0)
        {
            printf("  Invalid input! Please enter a whole number. (No attempt used)\n");
            continue;   /* ask again without counting an attempt */
        }

        /* Input validation 2: must be inside the allowed range */
        if (guess < 1 || guess > maxNumber)
        {
            printf("  Out of range! Please enter a number from 1 to %d. (No attempt used)\n",
                   maxNumber);
            continue;
        }

        attemptsUsed++;
        attemptsLeft = maxAttempts - attemptsUsed;

        if (guess == secret)
        {
            /* ---- WIN ---- */
            score = calculate_score(points, attemptsLeft);
            printf("\n  ===================== YOU WIN! =====================\n");
            printf("  Correct! The secret number was %d.\n", secret);
            printf("  Attempts used      : %d\n", attemptsUsed);
            printf("  Attempts remaining : %d\n", attemptsLeft);
            printf("  Round score        : (%d + 1) x %d = %d points\n",
                   attemptsLeft, points, score);
            printf("  ====================================================\n");
            return score;
        }
        else if (guess > secret)
        {
            printf("  >> Too HIGH! Try a smaller number.\n");
            if (guess - 1 < high)
            {
                high = guess - 1;   /* narrow down the possible range */
            }
        }
        else
        {
            printf("  >> Too LOW! Try a bigger number.\n");
            if (guess + 1 > low)
            {
                low = guess + 1;
            }
        }

        /* Show progress after every wrong guess */
        if (attemptsLeft > 0)
        {
            printf("  Attempts used: %d | Attempts left: %d\n", attemptsUsed, attemptsLeft);
            if (low == high)
            {
                printf("  Hint: the secret number must be %d!\n", low);
            }
            else
            {
                printf("  Hint: the secret number is between %d and %d.\n", low, high);
            }
        }
    }

    /* ---- LOSS: all attempts used without finding the number ---- */
    printf("\n  ==================== GAME OVER =====================\n");
    printf("  You ran out of attempts. The secret number was %d.\n", secret);
    printf("  Round score        : 0 points\n");
    printf("  ====================================================\n");
    return 0;
}
