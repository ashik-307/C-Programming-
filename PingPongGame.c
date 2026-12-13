#include <stdio.h>
#include <conio.h>
#include <windows.h>

#define SIZE 100

int ballX = 40, ballY = 12;
int ballDX = 1, ballDY = 1;

int playerY = 10;
int botY = 10;

int playerScore = 0;
int botScore = 0;



int stack[SIZE];
int top = -1;


void push(int position)
{
    if (top < SIZE - 1)
    {
        top++;
        stack[top] = position;
    }
}


void undo()
{
    if (top == -1)
    {
        printf("\nNo move to undo!");
        Sleep(500);
    }
    else
    {
        playerY = stack[top];
        top--;
    }
}


void draw()
{
    system("cls");

    printf("PLAYER: %d", playerScore);
    printf("              BOT: %d\n", botScore);

    for (int y = 0; y < 25; y++)
    {
        for (int x = 0; x < 80; x++)
        {
            if (x == 0 || x == 79)
                printf("|");

            else if (x == 40)
                printf(":");

            else if (x == 2 && y >= playerY && y < playerY + 5)
                printf("#");

            else if (x == 77 && y >= botY && y < botY + 5)
                printf("#");

            else if (x == ballX && y == ballY)
                printf("O");

            else
                printf(" ");
        }

        printf("\n");
    }

    printf("\nW = UP | S = DOWN | U = UNDO | X = EXIT");
}


int main(void)
{
    char key;
    int exitGame = 0;

    while (playerScore < 5 && botScore < 5 && exitGame == 0)
    {
        draw();

        // Player Control
        if (_kbhit())
        {
            key = _getch();

            if (key == 'w' || key == 'W')
            {
                if (playerY > 0)
                {
                    push(playerY);
                    playerY--;
                }
            }

            else if (key == 's' || key == 'S')
            {
                if (playerY < 20)
                {
                    push(playerY);
                    playerY++;
                }
            }

            else if (key == 'u' || key == 'U')
            {
                undo();
            }

            else if (key == 'x' || key == 'X')
            {
                exitGame = 1;
                break;
            }
        }

  
        ballX += ballDX;
        ballY += ballDY;

        if (ballY <= 0 || ballY >= 24)
            ballDY = -ballDY;


        if (ballX == 3 &&
            ballY >= playerY &&
            ballY < playerY + 5)
        {
            ballDX = 1;
        }


        if (ballX == 76 &&
            ballY >= botY &&
            ballY < botY + 5)
        {
            ballDX = -1;
        }

        
        if (botY + 2 < ballY)
            botY++;

        else if (botY + 2 > ballY)
            botY--;

        if (ballX <= 1)
        {
            botScore++;
            ballX = 40;
            ballY = 12;
        }

        if (ballX >= 78)
        {
            playerScore++;
            ballX = 40;
            ballY = 12;
        }

        Sleep(80);
    }

    system("cls");

    if (playerScore == 5)
        printf("YOU WIN!");
    else if (botScore == 5)
        printf("BOT WINS!");
    else
        printf("GAME EXITED!");

    printf("\nFinal Score: %d - %d",
           playerScore, botScore);

    return 0;
}
