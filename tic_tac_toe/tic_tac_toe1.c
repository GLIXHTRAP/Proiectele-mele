/************************************************************************************************************************************************************
*@file tic_tac_toe.c
*@This is a simple yet entertaining and fun game with multiple levels of difficulty.
*
*This is a simple game where the player competes against the computer. It supports different levels of difficulty and includes functionality to save and to 
*load the game state.
*
*@autor Constantin Petru
*@date 2025-01-18
*************************************************************************************************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>
#include <conio.h>
#include <string.h>

/**************************************************
*@struct GameState
*@brief Structure to store the game state.
****************************************************/
typedef struct
{
    int level;       /** <- The difficulty level of the game.*/
    int score;       /** <- The player's score.*/
    char Player;     /** <- The character chosed by the player*/   
}GameState; 


/***************************************************************
 * @brief Saves the current game state to a file.
 * 
 * @param filename The name of the file to save the game state.
 * @param state Pointer to the GameState structure to be saved.
 ***************************************************************/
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

/************************************************************************
 * @brief Loads the game state from a file.
 * 
 * @param filename The name of the file to load the game state from.
 * @param state Pointer to the GameState structure to load the data into.
 ************************************************************************/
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



/*******************************************
 * @brief Displays the game board.
 * 
 * @param n The size of the board (n x n).
 * @param board The game board.
 *******************************************/
void ShowChart(unsigned int n,char board[][n]) 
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



/***************************************************************************
 * @brief Clears the game board by replacing all cells with a space character.
 * 
 * @param n The size of the board (n x n).
 * @param board The game board.
 *  
 **************************************************************************/
void EraseChart(unsigned int n, char board[][n]) 
{
    for(unsigned int i = 0; i < n; i++)
    {
        for(unsigned int j = 0; j < n; j++)
        {
            board[i][j] = ' ';
        }
    }
}



/****************************************************
 * @brief Allows the player to make a move.
 * 
 * @param n The size of the board (n x n).
 * @param board The game board.
 * @param Player The character chosen by the player.
 ********************************************************/

void PlayerMove(unsigned int n, char board[][n], char Player) //for player to position his move
{
    unsigned int x, y;

   
        printf("Enter row #(1-n): "); //The player choose the row where he want's to place the element
        scanf("%u", &x); 
        x--;

        printf("Enter column #(1-n): "); //The player choose the column where he want's to plave the element 
        scanf("%u", &y);
        y--;

        if(board[x][y] != ' ') printf("Invalid move!\n"); //If the position is occupied
        else
        {
            strcpy(board[x][y], Player);
        } 
}


/***************************************************************************
 * @brief Allows the computer to make a move (easy level).
 * 
 * @param n The size of the board (n x n).
 * @param board The game board.
 * @param Computer The character chosen by the computer.
 **************************************************************************/
void ComputerMove(unsigned int n, char board[][n], char Computer) //for the easy level decided by the player
{
    unsigned int x, y;

    do{
        x = rand()%n; //randomize the line
        y = rand()%n; //randomize the column
    }while(board[x][y] != ' ');

    if(isFreeSpace(n, board)) strcpy(board[x][y], Computer);
    else{
        ShowTheWinner(n, board, Player, Computer);
    }
}  


/**************************************************************************
 * @brief Allows the computer to make a move (medium level).
 * 
 * @param n The size of the board (n x n).
 * @param board The game board.
 * @param Computer The character chosen by the computer.
 * @param Player The character chosen by the player.
 **************************************************************************/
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


/**********************************************************************************************
 * @brief Checks if there are any free spaces on the board.
 * 
 * @param n The size of the board (n x n).
 * @param board The game board.
 * @return true if there are free spaces, false otherwise.
 **********************************************************************************************/
bool isFreeSpace(unsigned int n, char board[][n]) // checks for the free space in the chart
{
    for(unsigned int i = 0; i < n; i++)
    {
        for(unsigned int j = 0; j < n; j++)
        if(board[i][j] != ' ') return true; //returns true if there is a free space
    }
    return false; //returns false if the spaces are full
}


/***************************************************************************************
 * @brief Checks if there is a winner on the board.
 * 
 * @param n The size of the board (n x n).
 * @param board The game board.
 * @return The character of the winner, or a space character if there is no winner.
 ***************************************************************************************/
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


/***********************************************************************
*@brief Displays the winner of the round
*@param n The size of the board(n x n)
*@param board The game board
*@param Player The character chosen by the player
*@param Computer The character chosen by the computer
************************************************************************/
void ShowTheWinner(unsigned int n, char board[][n], char Player, char Computer) //finds the winner and desplays it on the console
{
    char winner = checkWinner(n, board);
    if(winner == Player) printf("You win!\n"); //if the player is the winner, it shows on the screen
    else if(winner == Computer) printf("Computer wins!\n"); //if the computer is the winner, it shows on the screen
    else printf("It's a draw!\n");
}



/*******************************************************************************************
*@brief The main function of the program.
*
*Prompts the user to configure the game, handles the game loop, and manages game logic.
*
*@return 0 on successful execution.
*********************************************************************************************/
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
        Computer = possible_character[(random_index + 1)%length]; // if it is the same character as the player's character, it will choose the next one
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



 printf("As a short info about this game, it was made by me, @author, a simple student of the University Politehnica of Bucharest, in the first semester of the first year of college. I hope you enjoyed it! I can tell i enjoyed creating this game, just because I could learn more about programming languages\n");
   return 0;
}
