#include <stdio.h>
#include <stdlib.h>

#define QUEUE_SIZE 5

struct Queue {
    int arr[QUEUE_SIZE];
    int front;
    int rear;
    int count;
};

int moveFrequency[3] = {0, 0, 0};

void initializeQueue(struct Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

char *getMoveName(int move) {
    if (move == 1)
        return "Rock";
    else if (move == 2)
        return "Paper";
    else
        return "Scissors";
}

void deleteFromFront(struct Queue *q) {
    if (q->count == 0) {
        return;
    }

    q->front = (q->front + 1) % QUEUE_SIZE;
    q->count--;
}

void insertAtRear(struct Queue *q, int move) {
    if (q->count == QUEUE_SIZE) {
        printf("Queue is full. Removing oldest move: %s\n",
               getMoveName(q->arr[q->front]));
        deleteFromFront(q);
    }

    q->rear = (q->rear + 1) % QUEUE_SIZE;
    q->arr[q->rear] = move;
    q->count++;
}

void displayQueue(struct Queue q) {
    int i, index;

    if (q.count == 0) {
        printf("No recent moves yet.\n");
        return;
    }

    printf("Recent player moves: ");
    for (i = 0; i < q.count; i++) {
        index = (q.front + i) % QUEUE_SIZE;
        printf("%s", getMoveName(q.arr[index]));
        if (i < q.count - 1) {
            printf(" -> ");
        }
    }
    printf("\n");
}

void bubbleSortFrequency(int moves[], int frequency[], int size) {
    int i, j, tempMove, tempFrequency;

    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - 1 - i; j++) {
            if (frequency[j] < frequency[j + 1]) {
                tempFrequency = frequency[j];
                frequency[j] = frequency[j + 1];
                frequency[j + 1] = tempFrequency;

                tempMove = moves[j];
                moves[j] = moves[j + 1];
                moves[j + 1] = tempMove;
            }
        }
    }
}

void displayStatistics(void) {
    int moves[3] = {1, 2, 3};
    int frequency[3];

    frequency[0] = moveFrequency[0];
    frequency[1] = moveFrequency[1];
    frequency[2] = moveFrequency[2];

    bubbleSortFrequency(moves, frequency, 3);

    printf("\n MOVE FREQUENCY STATISTICS \n");
    printf("Moves sorted by frequency (highest to lowest):\n");

    for (int i = 0; i < 3; i++) {
        printf("%s: %d time(s)\n", getMoveName(moves[i]), frequency[i]);
    }
}

int getComputerMove(void) {
    return rand() % 3 + 1;
}

int decideWinner(int playerMove, int computerMove) {
    if (playerMove == computerMove) {
        return 0;
    }

    if ((playerMove == 1 && computerMove == 3) ||
        (playerMove == 2 && computerMove == 1) ||
        (playerMove == 3 && computerMove == 2)) {
        return 1;
    }

    return -1;
}

int main(void) {
    struct Queue recentMoves;
    int playerMove, computerMove, result;
    int playerScore = 0, computerScore = 0, drawCount = 0;
    int playAgain = 1;

    initializeQueue(&recentMoves);


    printf("WELCOME TO RPS ARENA\n");


    while (playAgain == 1) {
        printf("\nChoose your move:\n");
        printf("1. Rock\n");
        printf("2. Paper\n");
        printf("3. Scissors\n");
        printf("Enter your choice: ");

        if (scanf("%d", &playerMove) != 1) {
            printf("Invalid input. Exiting game.\n");
            return 0;
        }

        if (playerMove < 1 || playerMove > 3) {
            printf("Invalid choice! Please select 1, 2, or 3.\n");
            continue;
        }

        computerMove = getComputerMove();

        printf("\nYou chose: %s\n", getMoveName(playerMove));
        printf("Computer chose: %s\n", getMoveName(computerMove));

        result = decideWinner(playerMove, computerMove);

        if (result == 1) {
            printf("You win this round!\n");
            playerScore++;
        } else if (result == -1) {
            printf("Computer wins this round!\n");
            computerScore++;
        } else {
            printf("It's a draw!\n");
            drawCount++;
        }

        moveFrequency[playerMove - 1]++;
        insertAtRear(&recentMoves, playerMove);

        printf("\nCURRENT SCORE\n");
        printf("Player: %d | Computer: %d | Draws: %d\n",
               playerScore, computerScore, drawCount);

        displayQueue(recentMoves);

        printf("\nPlay again? (1 = Yes, 0 = No): ");
        if (scanf("%d", &playAgain) != 1) {
            printf("Invalid input. Exiting game.\n");
            break;
        }

        if (playAgain != 1) {
            playAgain = 0;
        }
    }


    printf("FINAL RESULT\n");
    printf("Player Score: %d\n", playerScore);
    printf("Computer Score: %d\n", computerScore);
    printf("Draws: %d\n", drawCount);

    if (playerScore > computerScore) {
        printf("Congratulations! You are the champion!\n");
    } else if (computerScore > playerScore) {
        printf("Computer is the champion! Better luck next time.\n");
    } else {
        printf("The game ends in a tie!\n");
    }

    displayStatistics();

    printf("\nThank you for playing RPS Arena!\n");

    return 0;
}