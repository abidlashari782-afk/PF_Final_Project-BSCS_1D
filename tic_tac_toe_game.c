#include <stdio.h>
#include <string.h>

#define SIZE 3
#define NAME_Len 30

/* color codes  */
#define RESET "\033[0m"
#define RED "\033[1;91m"
#define CYAN "\033[1;96m"
#define GREEN "\033[1;92m"
#define YELLOW "\033[1;93m"
#define WHITE "\033[37m"

/* Removes leftover characters from the input buffer */
void clearbuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
   }

/* Switches the color red for X and cyan for O */
void set_color(char p) {
    if (p == 'X')
        printf(RED);
    else
        printf(CYAN);
    }

/* board with empty cells */
void in_itboard(char b[SIZE][SIZE])
{
    int i, j;
    for (i = 0; i < SIZE; i++){
        for (j = 0; j < SIZE; j++){
        b[i][j] = ' ';}
}
}

/* Prints the colored board  */
void displayoard(char b[SIZE][SIZE]) {
    int i, j;
    printf("\n" GREEN "     1   2   3" RESET "\n");
    for (i = 0; i < SIZE; i++) {
        printf(WHITE "   +---+---+---+" RESET "\n");
        printf(GREEN " %d " RESET WHITE "|" RESET, i + 1);
        for (j = 0; j < SIZE; j++) {
            printf(" ");
            if (b[i][j] != ' ') {
                set_color(b[i][j]);
                printf("%c" RESET, b[i][j]);
            }
            else
                printf(" ");
            printf(WHITE " |" RESET);
        }
        printf("\n");
    }
    printf(WHITE "   +---+---+---+" RESET "\n\n");
}

/* Reads a player's name (spaces allowed). Empty name becomes "Player N" */
void rea_dname(char name[], int number)
    {
    int len;
    printf("Enter Player %d name: ", number);
    fgets(name, NAME_Len, stdin);
    len = strcspn(name, "\n");
    if (name[len] == '\0')
        clearbuffer();
    name[len] = '\0';
    if (len == 0)
        sprintf(name, "Player %d", number);
    }

/* Reads a valid empty cell and returns it through pointers */
void getmoves(char b[SIZE][SIZE], char p, char name[], int *row, int *col) {
    int r, c;
    while (1) {
        set_color(p);
        printf("%s (%c)" RESET ", enter row and column (1-3): ", name, p);
        if (scanf("%d %d", &r, &c) != 2) {
            clearbuffer();
            printf("Invalid input. Please enter two numbers.\n");
        }
        else if (r < 1 || r > SIZE || c < 1 || c > SIZE)
            {printf("Row and column must be between 1 and 3.\n");}
        else if (b[r - 1][c - 1] != ' ')
            {printf("That cell is already taken.\n");}
        else
            break;}
    clearbuffer();
    *row = r - 1;
    *col = c - 1;}

/* Returns 1 if player p has 3 in a row, column or diagonal */
int checkwinner (char b[SIZE][SIZE], char p)
   {
    int i;
    for (i = 0; i < SIZE; i++)
        {if ((b[i][0] == p && b[i][1] == p && b[i][2] == p) ||
            (b[0][i] == p && b[1][i] == p && b[2][i] == p))
            return 1;
        }
    return (b[0][0] == p && b[1][1] == p && b[2][2] == p) ||
           (b[0][2] == p && b[1][1] == p && b[2][0] == p);
}

/* Returns 1 if no empty cell is left */
int checkifdraw(char b[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++){
        for (j = 0; j < SIZE; j++){
            if (b[i][j] == ' ')
                return 0;}
    }
    return 1;
}

/* Changes the turn: 0 becomes 1 and 1 becomes 0 (uses a pointer) */
void switches_player(int *turn) {
    *turn = 1 - *turn;  }

/* Shows the rules of the game */
void showRules(void) {
    printf("\n" YELLOW "===== RULES =====" RESET "\n");
    printf("1. The game is for two players on the same computer.\n");
    printf("2. Player 1 plays " RED "X" RESET " and Player 2 plays " CYAN "O" RESET ". X goes first.\n");
    printf("3. Players take turns. Type the row and column (1-3) of an empty cell.\n");
    printf("4. The first player to get 3 in a row, column or diagonal wins.\n");
    printf("5. If all 9 cells are filled and nobody wins, the game is a draw.\n");
}

/* Asks for both names, then plays one full game */
void playGame(void) {
    char b[SIZE][SIZE];
    char names[2][NAME_Len];
    char symbols[2] = {'X', 'O'};
    int turn = 0, row, col;

    rea_dname(names[0], 1);
    rea_dname(names[1], 2);
    in_itboard(b);

    while (1) {
        displayoard(b);
        getmoves(b, symbols[turn], names[turn], &row, &col);
        b[row][col] = symbols[turn];
        if (checkwinner(b, symbols[turn])) {
            displayoard(b);
            set_color(symbols[turn]);
            printf("%s (%c) wins! Congratulations!\n" RESET, names[turn], symbols[turn]);
            return;
        }
        if (checkifdraw(b)) {
            displayoard(b);
            printf(YELLOW "It's a draw!" RESET "\n");
            return;
        }
        switches_player(&turn);
    }
}

int main(void) {
    int choice = 0;

    do {
        printf("\n" YELLOW "===== TIC TAC TOE =====" RESET "\n");
        printf(GREEN "1." RESET " Play\n");
        printf(GREEN "2." RESET " Rules\n");
        printf(GREEN "3." RESET " Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
            choice = 0;
        clearbuffer();

        switch (choice) {
            case 1:
                playGame();
                break;
            case 2:
                showRules();
                break;
            case 3:
                printf("Thanks for playing!\n");
                break;
            default:
                printf("Invalid choice. Please enter 1, 2 or 3.\n");
        }
    } while (choice != 3);

    return 0;
}
