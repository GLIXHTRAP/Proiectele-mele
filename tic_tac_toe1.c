#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include <conio.h>
#include <string.h>


void ShowChart(int n,char board[][n])
{
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            printf("%c | ", board[i][j]);
        }
        printf("\n");
        for(int j = 0; j < n; j++)
        {
            printf("--- ");
        }
        printf("\n");
    }
    printf("\n");
}

void EraseChart(int n, char board[][n])
{
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            board[i][j] = ' ';
        }
    }
}

void PlayerMove(int n, char board[][n])
{
    unsigned int x, y;

    do{
        printf("Enter row #(1-n): ");
        scanf("%u", &x);
        x--;

        printf("Enter column #(1-n): ");
        scanf("%u", &y);
        y--;

        if(board[x][y] != ' ') printf("Invalid move!\n");
        else
        {
            board[x][y] = Player;
            break;
        }
    }
}

void ComputerMove(int n, char board[][n])
{
    unsigned int x, y;

    do{
        x = rand()%n;
        y = rand()%n;
    }while(board[x][y] != ' ');

    if(isFreeSpace()) board[x][y] = Computer;
    else{
        ShowTheWinner();
    }
}   

bool isFreeSpace(int n, char board[][n])
{
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        if(board[i][j] != ' ') return true;
    }
    return false;
}

char checkWinner(int n, char board[][n])
{
    unsigned int i = 0, j = 0;
    bool ok = true; 
    while(i < n && ok == true)
    {
        if(board[i][j] != board[i+1][j]) ok = false;
        i++;
    }

    if(ok == true) return board[i][j];
    else{
        unsigned int i = 0, j = 0;
        while(j < n && ok == true)
        {
            if(board[i][j] != board[i][j+1]) ok = false;
            j++;
        }
        
        if(ok == true) return board[i][j];
        else{
            unsigned int i = 0, j = 0;
            while(i < n && j < n && ok == true)
            {
                if(board[i][j] != board[i+1][j+1]) ok = false;
                i++;
                j++;
            }

            if(ok == true) return board[i][j];
            else{
                unsigned int i = 0, j = n-1;
                while(i < n && j >= 0 && ok == true)
                {
                    if(board[i][j] != board[i+1][j-1]) ok = false;
                    i++;
                    j--;
                }

                if(ok == true) return board[i][j];
                else return ' ';
            }
        }

    }
}

void ShowTheWinner(int n, char board[][n])
{
    char winner = checkWinner(n, board);
    if(winner == Player) printf("You win!\n");
    else if(winner == Computer) printf("Computer wins!\n");
    else printf("It's a draw!\n");
}

int main(void)
{
    unsigned int n;
    printf("How bigger you want to be the chart?\n");
    scanf("%u", &n);

    char board[n][n], Player;

    printf("What character are you?\n");
        scanf("%c", &Player);
    
    srand(time(NULL));

    const char *possible_character = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int length = strlen(possible_character);
    int random_index = rand()%length;
    char Computer = possible_character[random_index];

    if(tolower(Computer) == tolower(Player))
    {
        Computer = possible_character[(random_index + 1)%length];
    }

        bool respone = false, winner = false;
    
    do
    {
        

        EraseChart(n, board);

        while(false == false && isFreeSpace(n, board))
        {
            ShowChart(n, board);

            PlayerMove(n, board);
            winner = checkWinner(n, board);
            if(winner != false || isFreeSpace(n, board) == false)
            {
                break;
            }

            ComputerMove(n, board);
            winner = checkWinner(n, board);
            if(winner != false || isFreeSpace(n, board) == false)
            {
                break;
            }
        }

        ShowChart(n, board);
        ShowTheWinner(n, board);

        printf("\nWould you like to play again? (Y/N): ");
      scanf("%c", &response);
      response = toupper(response);
    } while(respone == 'Y');
   return 0;
}