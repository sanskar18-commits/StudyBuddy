#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

struct User
{
    char name[50];
    int mood;
    int score;
    int sessions;
};
//testing
struct Question
{
    char ques[100];
    char optA[50];
    char optB[50];
    char optC[50];
    char optD[50];
    char answer;
};

struct User user;

// ---------------- FILE HANDLING ----------------
void saveData()
{
    FILE *f = fopen("data.txt", "w");
    if (f != NULL)
    {
        fprintf(f, "%s %d %d %d", user.name, user.mood, user.score, user.sessions);
        fclose(f);
    }
}

void loadData()
{
    FILE *f = fopen("data.txt", "r");
    if (f != NULL)
    {
        fscanf(f, "%s %d %d %d", user.name, &user.mood, &user.score, &user.sessions);
        fclose(f);
    }
    else
    {
        user.score = 0;
        user.sessions = 0;
    }
}

// ---------------- TIC TAC TOE ----------------
char board[3][3];

void initBoard()
{
    char ch = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ch++;
}

void displayBoard()
{
    printf("\n");
    for (int i = 0; i < 3; i++)
    {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i < 2)
            printf("\n-----------\n");
    }
    printf("\n");
}

int checkWin()
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return 1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return 1;
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return 1;

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return 1;

    return 0;
}

void ticTacToe()
{
    initBoard();
    int move, turn = 0;

    printf("\nTic Tac Toe (You = X, Computer = O)\n");

    while (turn < 9)
    {
        displayBoard();

        if (turn % 2 == 0)
        {
            printf("Enter position (1-9): ");
            scanf("%d", &move);

            int r = (move - 1) / 3;
            int c = (move - 1) % 3;

            if (move < 1 || move > 9 || board[r][c] == 'X' || board[r][c] == 'O')
            {
                printf("Invalid move!\n");
                continue;
            }

            board[r][c] = 'X';
        }
        else
        {
            int r, c;
            do
            {
                r = rand() % 3;
                c = rand() % 3;
            } while (board[r][c] == 'X' || board[r][c] == 'O');

            board[r][c] = 'O';
            printf("Computer played.\n");
        }

        if (checkWin())
        {
            displayBoard();
            if (turn % 2 == 0)
            {
                printf("You win!\n");
                user.score += 5;
            }
            else
            {
                printf("Computer wins!\n");
            }
            return;
        }

        turn++;
    }

    displayBoard();
    printf("Match draw!\n");
}

// ---------------- QUESTION FUNCTION ----------------
void askQuestions(struct Question qbank[], int total)
{
    int asked[50] = {0};
    int numQuestions = (rand() % 4) + 3;

    printf("\nYou will be asked %d questions:\n", numQuestions);

    for (int i = 0; i < numQuestions; i++)
    {
        int index;

        do
        {
            index = rand() % total;
        } while (asked[index]);

        asked[index] = 1;

        printf("\nQ%d: %s\n", i + 1, qbank[index].ques);
        printf("A) %s\nB) %s\nC) %s\nD) %s\n",
               qbank[index].optA,
               qbank[index].optB,
               qbank[index].optC,
               qbank[index].optD);

        char ans;
        printf("Your answer: ");
        scanf(" %c", &ans);
        ans = toupper(ans);

        if (ans == qbank[index].answer)
        {
            printf("Correct answer\n");
            user.score += 10;
        }
        else
        {
            printf("Wrong answer\n");
        }
    }
}

// ---------------- LOAD QUESTIONS FROM FILE ----------------
int loadQuestions(struct Question qbank[], int maxQuestions)
{
    FILE *f = fopen("questions.txt", "r");
    if (f == NULL)
    {
        printf("Error: Could not open questions.txt\n");
        return 0;
    }

    int count = 0;
    char line[300];

    while (fgets(line, sizeof(line), f) && count < maxQuestions)
    {
        line[strcspn(line, "\n")] = '\0';

        char *token;

        token = strtok(line, "|");
        if (!token) continue;
        strncpy(qbank[count].ques, token, 99);

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(qbank[count].optA, token, 49);

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(qbank[count].optB, token, 49);

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(qbank[count].optC, token, 49);

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(qbank[count].optD, token, 49);

        token = strtok(NULL, "|");
        if (!token) continue;
        qbank[count].answer = token[0];

        count++;
    }

    fclose(f);
    return count;
}

// ---------------- MAIN ----------------
int main()
{
    srand(time(NULL));
    loadData();

    printf("===== STUDY BUDDY (C QUIZ) =====\n");

    printf("Enter Name: ");
    scanf("%s", user.name);

    printf("Mood (1-10)? ");
    scanf("%d", &user.mood);

    if (user.mood <= 4)
    {
        printf("\nLow mood detected. Let's play a game!\n");
        ticTacToe();
    }

    struct Question cQ[100];
    int total = loadQuestions(cQ, 100);

    if (total == 0)
    {
        printf("No questions loaded. Exiting.\n");
        return 1;
    }

    printf("Loaded %d questions from file.\n", total);

    askQuestions(cQ, total);

    user.sessions++;

    printf("\n===== PROGRESS =====\n");
    printf("Sessions: %d\n", user.sessions);
    printf("Score: %d\n", user.score);

    if (user.score >= 150)
    {
        printf("You are well prepared!\n");
    }

    saveData();
    printf("\nData Saved Successfully!\n");

    return 0;
}