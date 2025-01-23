#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include <conio.h>
#include <string.h>

typedef struct
{
    int level;
    int score;
    char Player;
}GameState; //structure for the game state

void saveGameState(const char *filename, GameState *state) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Failed to open file for writing");
        return;
    }

    // Write the game state to the file
    fwrite(state, sizeof(GameState), 1, file);

    fclose(file);
    printf("Game state saved to %s\n", filename);
}

void loadGameState(const char *filename, GameState *state) {
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Failed to open file for reading");
        return;
    }

    // Read the game state from the file
    fread(state, sizeof(GameState), 1, file);

    fclose(file);
    printf("Game state loaded from %s\n", filename);
}

void ShowChart(unsigned int n,char board[][n]) //create the chart for tic tac toe
{
    for(unsigned int i = 0; i < n; i++)        
    {
        for(unsigned int j = 0; j < n; j++)    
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

void EraseChart(unsigned int n, char board[][n]) //cleans the chart
{
    for(unsigned int i = 0; i < n; i++)
    {
        for(unsigned int j = 0; j < n; j++)
        {
            board[i][j] = ' ';
        }
    }
}

void PlayerMove(unsigned int n, char board[][n], char Player) //for player to position his move
{
    unsigned int x, y;

   
        printf("Enter row #(1-n): ");
        scanf("%u", &x);
        x--;

        printf("Enter column #(1-n): ");
        scanf("%u", &y);
        y--;

        if(board[x][y] != ' ') printf("Invalid move!\n");
        else
        {
            strcpy(board[x][y], Player);
        } 
}

void ComputerMove(unsigned int n, char board[][n], char Computer) //for the easy level decided by the player
{
    unsigned int x, y;

    do{
        x = rand()%n;
        y = rand()%n;
    }while(board[x][y] != ' ');

    if(isFreeSpace(n, board)) strcpy(board[x][y], Computer);
    else{
        ShowTheWinner(n, board, Player, Computer);
    }
}  

void ComputerMove1(unsigned int n, char board[][n], char Computer, char Player) //for the medium level decided by the player
{
    unsigned int x, y;

    x = rand()%n; //generates a random number for the row
    y = rand()%n; //generates a random number for the column

    if(board[x][y] == ' ') //if the space is free
    {
        strcpy(board[x][y], Computer);
    }
    else{
        if(strcmp(board[x][y], Player) == 0)//if the space is occupied by the player. If yes, it searches so it can block the next step of the player so it can not won so easy 
        {
            if(board[x-1][y] == Player) strcpy(board[x+1][y], Computer);
            else if(strcmp(board[x+1][y], Player) == 0) strcpy(board[x-1][y], Computer);
            else if(strcmp(board[x][y-1], Player) == 0) strcpy(board[x][y+1], Computer);
            else if(strcmp(board[x][y+1], Player) == 0)strcpy(board[x][y-1], Computer);
            else if(strcmp(board[x-1][y-1], Player) == 0) strcpy(board[x+1][y+1], Computer);
            else if(strcmp(board[x+1][y+1], Player) == 0)strcpy(board[x-1][y-1], Computer);
            else if(strcmp(board[x-1][y+1], Player) == 0) strcpy(board[x+1][y-1], Computer);
            else if(strcmp(board[x+1][y-1], Player) == 0)strcpy(board[x-1][y+1], Computer);
            else ComputerMove1(n, board, Computer, Player);           
        } 
    }
    ShowTheWinner(n, board, Player, Computer);    
}

bool isFreeSpace(unsigned int n, char board[][n]) // checks for the free space in the chart
{
    for(unsigned int i = 0; i < n; i++)
    {
        for(unsigned int j = 0; j < n; j++)
        if(board[i][j] != ' ') return true; //returns true if there is a free space
    }
    return false; //returns false if the spaces are full
}

char checkWinner(unsigned int n, char board[][n]) //checks for the winner
{
    unsigned int i = 0, j = 0;
    bool ok = true; 
    while(i < n && ok == true)
    {
        if(board[i][j] != board[i+1][j]) ok = false; //checks if is a full column
        i++;
    }

    if(ok == true) return board[i][j];
    else{
        unsigned int i = 0, j = 0;
        while(j < n && ok == true)
        {
            if(board[i][j] != board[i][j+1]) ok = false; //checks if is a full row
            j++;
        }
        
        if(ok == true) return board[i][j];
        else{
            unsigned int i = 0, j = 0;
            while(i < n && j < n && ok == true)
            {
                if(board[i][j] != board[i+1][j+1]) ok = false; //checks if the main diagonal is full
                i++;
                j++;
            }

            if(ok == true) return board[i][j];
            else{
                unsigned int i = 0, j = n-1;
                while(i < n && j >= 0 && ok == true)
                {
                    if(board[i][j] != board[i+1][j-1]) ok = false; //checks id the secondary diagonal is full
                    i++;
                    j--;
                }

                if(ok == true) return board[i][j];
                else return ' '; //returns space if there are no conditions met
            }
        }

    }
}

void ShowTheWinner(unsigned int n, char board[][n], char Player, char Computer) //finds the winner and desplays it on the console
{
    char winner = checkWinner(n, board);
    if(winner == Player) printf("You win!\n"); //player is the winner
    else if(winner == Computer) printf("Computer wins!\n"); //computer is the winner
    else printf("It's a draw!\n");
}


int main(void)
{
    unsigned int n;
    printf("How bigger you want to be the chart?\n"); //the player chooses the size of the chart
    scanf("%u", &n);

    char board[n][n], Player;
   
    printf("What character are you?\n"); //the player chooses the character
        scanf("%c", &Player);
    

    printf("What is your difficulty level?(1,2,3)\n"); //the player chooses the difficulty level
    printf("1)Easy\n");
    printf("2)Medium\n");
    printf("3)Hard\n");

    unsigned int level;

    scanf("%u", &level);

    bool winner = false;

    srand(time(NULL)); //to randomize fast the computer's moves

    const char* possible_character = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"; //an array of char for the computer to choose its character to play with
    int length = strlen(possible_character); //stores the length of the array
    int random_index = rand()%length; // generates a random number for the index
    char Computer = possible_character[random_index]; //stores the character that the computer will play with

    if(tolower(Computer) == tolower(Player))
    {
        Computer = possible_character[(random_index + 1)%length]; // if is the same character, it will choose the next one
    }

    switch(level)
    {
        case 1:
                 do
                    {
                        EraseChart(n, board);
                        while(winner == false && isFreeSpace(n, board))
                        {
                            ShowChart(n, board);

                            PlayerMove(n, board, Player);
                            winner = checkWinner(n, board);
                            if(winner != false || isFreeSpace(n, board) == false)  break;

                            ComputerMove(n, board, Computer);
                            winner = checkWinner(n, board);
                             if(winner != false || isFreeSpace(n, board) == false) break;
                        }

                        ShowChart(n, board);
                        ShowTheWinner(n, board, Player, Computer);

                        printf("\nWould you like to play again? (Y/N): ");
                        char response;
                        scanf("%c", &response);
                    } while(response == 'Y' || response == 'y');
        break;



        case 2:
                 do
                    {
                        EraseChart(n, board);
                        while(winner == false && isFreeSpace(n, board))
                        {
                            ShowChart(n, board);

                            PlayerMove(n, board, Player);
                            winner = checkWinner(n, board);
                            if(winner != false || isFreeSpace(n, board) == false)  break;

                            ComputerMove1(n, board, Computer, Player);
                            winner = checkWinner(n, board);
                             if(winner != false || isFreeSpace(n, board) == false) break;
                        }

                        ShowChart(n, board);
                        ShowTheWinner(n, board, Player, Computer);

                        printf("\nWould you like to play again? (Y/N): ");
                        char response;
                        scanf("%c", &response);
                    } while(response == 'Y' || response == 'y');
        break;
    }



    printf("As a short info about this game, it was made by me, a simple student of the University Politehnica of Bucharest, in the first semester of the first year of college. I hope you enjoyed it! I can tell i enjoyed creating this game, just because I could learn more about programming languages\n");
   return 0;
}