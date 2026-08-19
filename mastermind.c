#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WHITEBG "\033[30;47m"
#define RED     "\033[0;31m"
#define ORANGE  "\033[38;2;255;165;0m"
#define REDORG  "\033[38;2;255;83;73m"
#define YELLOW  "\033[1;33m"
#define YELGRE  "\033[38;2;154;205;50m"
#define GREEN   "\033[0;32m"
#define CYAN    "\033[38;2;0;235;235m"
#define BLUE    "\033[0;34m"
#define PURPLE  "\033[0;35m"
#define MAGENTA "\033[38;2;235;0;235m"
#define RESET   "\033[0m"


int size;
int colorsInPlay;
int allowedGuesses;
int difficulty;

int replay();
void validSequence(char temp[]);
void printColors(char array[]);
void printColorsInPlay(int difficulty);
int checkSpot(char a[], char g[]);
int checkNumber(char a[], char g[]);
void results(int correctNumber, int correctSpot);
void randomGame(char answer[]);
void playerGame(char answer[]);

int main(){
    /* main
       Establishes the game, setting up the version by choosing between single or multiplayer, and which difficulty to play on.
       After generating the game, the information, including guess number, number of correct colors, and your guess, is displayed
       After game is finished, gives option to replay, either running the game again, keeping the player counter the same, or exiting the program
    */
    int players;
    int playertracker=0;
    int game=0;
    srand(time(NULL));
    printf("Welcome to Mastermind\n\n");
    printf("How many players? (1 or 2)?\n");
    while(playertracker==0){
        if(scanf("%d",&players) !=1){
            int ch;
            while(((ch = getchar()) !='\n')&&(ch != EOF)){}
            //  printf("Invalid input, try again\n");
        }
        if((players!=1)&&(players!=2))
            printf("Enter 1 or 2\n");
        else
            playertracker++;
    }
    while(game<1){
        int difftracker=0;
        difficulty=0;
        int loopy=0;
        printf("Select a difficulty:\n1. Easy - Pick a sequence of 3 colors out of 4 options. You have 5 guesses.\n2. Normal - Pick a sequence of 4 colors out of 6 options. You have 10 guesses.\n3. Hard - Pick a sequence of 5 colors out of 8 options. You have 15 guesses.\n");
        while(difftracker==0){
            if(scanf("%d",&difficulty) !=1){
                int ch;
                while(((ch = getchar()) !='\n')&&(ch != EOF)){}
            }
            if((difficulty!=1)&&(difficulty!=2)&&(difficulty!=3))
                printf("Enter a 1, 2, or 3\n");
            else
                difftracker++;
        }
        switch (difficulty){
            case 1:
                size=3;
                allowedGuesses=5;
                colorsInPlay=4;
                printf("Easy selected.\n");
                break;
            case 2:
                size=4;
                allowedGuesses=10;
                colorsInPlay=6; 
                printf("Normal selected.\n");
                break;
            case 3:
                size=5;
                allowedGuesses=15;
                colorsInPlay=8;
                printf("Hard selected.\n");
                break;
            default:
                break;
        }
        char guess[size];
        char answer[size];
        if(players==1){
            randomGame(answer);
        }
        else if(players==2){
            playerGame(answer);
        }

        printf("Answer stored\n");
        printf("Guesser, you have %d guesses. Enter your first %d color sequence:\n",allowedGuesses,size);
        printColorsInPlay(difficulty);
        while (loopy<allowedGuesses){
            char temp[size];

            printf("%s%d%s. Enter colors as '",WHITEBG,loopy+1,RESET);
            for(int q=0;q<size;q++)
                printf("X");
            printf("':\n");

            validSequence(temp);
            for(int k=0;k<size;k++){
                guess[k]=temp[k];
            }

            printf("Your guess was: ");
            printColors(guess);
            int correctSpot=checkSpot(answer, guess);
            int correctNumber=checkNumber(answer, guess)-correctSpot;
            if(correctSpot==size){
                printf("Correct! The answer was: ");
                printColors(answer);
                printf("You got the answer in %d guesses!\n",loopy+1);
                break;
            }

            else{
                results(correctNumber,correctSpot);
            }
            loopy++;

            if(loopy==allowedGuesses){
                printf("Incorrect! The answer was: ");
                printColors(answer);
                printf("Better luck next time!\n");
            }
        }
        game=replay();
    }
}  

int checkNumber(char a[size], char g[size]){
    /* checkNumber
        This function is in charge of checking the number of correct colors in your guess.
        Parameters:
            char a: the correct answer
            char g: the guess
        Returns:
            correctNumber: the correct number of colors in the guess
    */
    int correctNumber=0;
    int aColors[colorsInPlay];
    int gColors[colorsInPlay];
    for(int j=0;j<colorsInPlay;j++){
        aColors[j]=0;
        gColors[j]=0;
    }

    for(int i=0;i<size;i++)
        switch (a[i]){
            case 'R':
                aColors[0]++;
                break;
            case 'Y':
                aColors[1]++;
                break;
            case 'G':
                aColors[2]++;
                break;
            case 'B':
                aColors[3]++;
                break;
            case 'O':
                aColors[4]++;
                break;
            case 'P':
                aColors[5]++;
                break;        
            case 'C':
                aColors[6]++;
                break;          
            case 'M':
                aColors[7]++;
                break;
            default:
                break;
        }
    for(int j=0;j<size;j++)
        switch (g[j]){
            case 'R':
                gColors[0]++;
                break;
            case 'Y':
                gColors[1]++;
                break;
            case 'G':
                gColors[2]++;
                break;
            case 'B':
                gColors[3]++;
                break;
            case 'O':
                gColors[4]++;
                break;
            case 'P':
                gColors[5]++;
                break;
            case 'C':
                gColors[6]++;
                break;
            case 'M':
                gColors[7]++;
                break;
            default:
                break;      
        }

    for(int i=0;i<colorsInPlay;i++){//checks to see if the # of a color guessed is equal to the number of that color
        if(aColors[i]>=gColors[i])
             correctNumber+=gColors[i];
        else if(aColors[i]<gColors[i])
             correctNumber+=aColors[i];
    }
    return correctNumber;
}

int checkSpot(char a[size], char g[size]){
    /* checkSpot
        checks how many of the guessed colors are in the right spot.
        Parameters:
            char a: the correct answer
            char g: the guess
        Returns:
            correctNumber: the correct number of colors in the right spot in the guess
    */
    int correctSpot=0;
    for(int i=0;i<size;i++)
        if(a[i]==g[i])
            correctSpot++;
    return correctSpot;
} 
void results(int correctNumber, int correctSpot){
    /* results
        prints the number of correct colors and spaces, with some varying visual effects based on difficulty
    */
    if(difficulty==1){
        switch (correctNumber){
            case 0:
                printf("%sNo%s right colors in the wrong spaces\n", RED, RESET);
                break;
            case 1:
                printf("%s1%s right color in the wrong space\n", ORANGE, RESET);
                break;
            case 2:
                printf("%s2%s right colors in the wrong spaces\n", YELLOW, RESET);
                break;
            case 3:
                printf("%s3%s right colors in the wrong spaces\n", GREEN, RESET);
                break;
            default:
                break;
        }
        switch (correctSpot){
            case 0:
                printf("%sNo%s right colors in the right spaces\n", RED, RESET);
                break;
            case 1:
                printf("%s1%s right color in the right space\n", ORANGE, RESET);
                break;
            case 2:
                printf("%s2%s right colors in the right spaces\n", YELLOW, RESET);
                break;
            case 3:
                printf("%s3%s right colors in the right spaces\n", GREEN, RESET);
                break;
            default:
                break;
        }
    }
    else if(difficulty==2){
        switch (correctNumber){
            case 0:
                printf("%sNo%s right colors in the wrong spaces\n", RED, RESET);
                break;
            case 1:
                printf("%s1%s right color in the wrong space\n", REDORG, RESET);
                break;
            case 2:
                printf("%s2%s right colors in the wrong spaces\n", ORANGE, RESET);
                break;
            case 3:
                printf("%s3%s right colors in the wrong spaces\n", YELLOW, RESET);
                break;
            case 4:
                printf("%s4%s right colors in the wrong spaces\n", GREEN, RESET);
                break;
            default:
                break;
        }
        switch (correctSpot){
            case 0:
                printf("%sNo%s right colors in the right spaces\n", RED, RESET);
                break;
            case 1:
                printf("%s1%s right color in the right space\n", REDORG, RESET);
                break;
            case 2:
                printf("%s2%s right colors in the right spaces\n", ORANGE, RESET);
                break;
            case 3:
                printf("%s3%s right colors in the right spaces\n", YELLOW, RESET);
                break;
            case 4:
                printf("%s4%s right colors in the right spaces\n", GREEN, RESET);
                break;
            default:
                break;
        }
    }
    else if(difficulty==3){
        switch (correctNumber){
            case 0:
                printf("%sNo%s right colors in the wrong spaces\n", RED, RESET);
                break;
            case 1:
                printf("%s1%s right color in the wrong space\n", REDORG, RESET);
                break;
            case 2:
                printf("%s2%s right colors in the wrong spaces\n", ORANGE, RESET);
                break;
            case 3:
                printf("%s3%s right colors in the wrong spaces\n", YELLOW, RESET);
                break;
            case 4:
                printf("%s4%s right colors in the wrong spaces\n", YELGRE, RESET);
                break;
            case 5:
                printf("%s5%s right colors in the wrong spaces\n", GREEN, RESET);
            default:
                break;
        }
        switch (correctSpot){
            case 0:
                printf("%sNo%s right colors in the right spaces\n", RED, RESET);
                break;
            case 1:
                printf("%s1%s right color in the right space\n", REDORG, RESET);
                break;
            case 2:
                printf("%s2%s right colors in the right spaces\n", ORANGE, RESET);
                break;
            case 3:
                printf("%s3%s right colors in the right spaces\n", YELLOW, RESET);
                break;
            case 4:
                printf("%s4%s right colors in the right spaces\n", YELGRE, RESET);
                break;
            case 5:
                printf("%s5%s right colors in the right spaces\n", GREEN, RESET);
            default:
                break;
        }
    }
}
void printColors(char array[size]){
    /* printColors
        prints the colors, with the visual effects to change the colors
    */
    for(int j=0;j<size;j++){
        if(j>0)
            printf(", ");
        switch (array[j]){
            case 'R':
                printf("%sRed%s", RED, RESET);
                break;
            case 'O':
                printf("%sOrange%s", ORANGE, RESET);
                break;
            case 'Y':
                printf("%sYellow%s", YELLOW, RESET);
                break;
            case 'G':
                printf("%sGreen%s", GREEN, RESET);
                break;
            case 'C':
                printf("%sCyan%s", CYAN, RESET);
                break;
            case 'B':
                printf("%sBlue%s", BLUE, RESET);
                break;
            case 'P':
                printf("%sPurple%s", PURPLE, RESET);
                break;
            case 'M':
                printf("%sMagenta%s", MAGENTA, RESET);
                break;
            default:
                break;
        }
    }
    printf("\n");
}
void printColorsInPlay(int difficulty){
    /* printColorsInPlay
        prints the colors in play dependent on the difficulty selected
    */
    printf("Colors in play: ");
    if((difficulty==1)||(difficulty==2)||(difficulty==3)){
        printf("R: %sRed%s ",RED,RESET);
        if((difficulty==2)||(difficulty==3)){
            printf("O: %sOrange%s ",ORANGE,RESET);
        }
        printf("Y: %sYellow%s ",YELLOW,RESET);
        printf("G: %sGreen%s ",GREEN,RESET);
        if((difficulty==3)){
            printf("C: %sCyan%s ",CYAN,RESET);
        }
        printf("B: %sBlue%s ",BLUE,RESET);
        if((difficulty==2)||(difficulty==3)){
            printf("P: %sPurple%s ",PURPLE,RESET);
        }
        if((difficulty==3)){
            printf("M: %sMagenta%s ",MAGENTA,RESET);
        }
        printf("\n");
    }
}
void randomGame(char answer[size]){
    /* randomGame
        generates a random game
    */
    int random;
    for(int i=0;i<size;i++){
        random=rand()%colorsInPlay;
        switch (random){
            case 0:
                answer[i]='R';
                break;
            case 1:
                answer[i]='Y';
                break;
            case 2:
                answer[i]='G';
                break;
            case 3:
                answer[i]='B';
                break;
            case 4:
                answer[i]='O';
                break;
            case 5:
                answer[i]='P';
                break;
            case 6:
                answer[i]='C';
                break;
            case 7:
                answer[i]='M';
                break;
            default:
                break;
        }
    }
}
void playerGame(char answer[size]){
    /* playerGame
        prompts player 1 to enter their sequence, then hides it behind a wall of newlines
    */
    char tempAnswer[size];
    printf("Mastermind, enter your %d color sequence as '",size);
    for(int q=0;q<size;q++)
        printf("X");
    printf("'\n");
    printColorsInPlay(difficulty);
    validSequence(tempAnswer);

    for(int i=0;i<size;i++){
        answer[i]=tempAnswer[i];
    }
    printf("Hiding answer...\n");
    for(int j=0;j<35;j++)
        printf("\n");
}
void validSequence(char temp[size]){
    /* validSquence
        takes the temporarily inputted guess, and checks for size, characters, and correct colors based on difficulty
        prints an error if anything is out of place
    */
    char check[30];
    int checkSize;
    int validInput;
    int validLoop=0;
    while(validLoop<1){
        validInput=0;
        if(scanf("%s",check) != 1){
            int ch;
            while(((ch = getchar()) !='\n')&&(ch != EOF)){}
            printf("Invalid input, try again1\n");
        }
        for(checkSize=0;check[checkSize]!='\0';checkSize++);
        if(checkSize>size)
            printf("Input too big, try again\n");
        else if(checkSize<size)
            printf("Input too small, try again\n");
        else{
            for(int j=0;j<size;j++){
                if(difficulty==1){
                    if((check[j]!='R')&&(check[j]!='Y')&&(check[j]!='G')&&(check[j]!='B'))
                        validInput++;
                }
                else if(difficulty==2){
                    if((check[j]!='R')&&(check[j]!='O')&&(check[j]!='Y')&&(check[j]!='G')&&(check[j]!='B')&&(check[j]!='P'))
                        validInput++;
                }
                else if(difficulty==3){
                    if((check[j]!='R')&&(check[j]!='O')&&(check[j]!='Y')&&(check[j]!='G')&&(check[j]!='B')&&(check[j]!='C')&&(check[j]!='P')&&(check[j]!='M'))
                        validInput++;
                }
            }
            if(validInput!=0){
                printf("Invalid character detected. Try again\n");
            }
            else if(validInput==0){
                for(int i=0;i<size;i++){
                    temp[i]=check[i];
                }
                validLoop++;
            }
        }
    }
}
int replay(){
    /* replay
        asks the user if they would like to replay, checking for a valid input, then either resets the game, or closes the program
    */        
    int checkSize;
    char temp[30];
    char again;
    int loop=0;
    printf("Would you like to play again? (Y/N)\n");
    while(loop<1){
        checkSize=0;
        if(scanf(" %s",temp)!=1){
            int ch;
            while(((ch = getchar()) != '\n') && (ch != EOF)){}
            printf("Invalid input, try again\n");
        }
        for(int i=0;temp[i]!='\0';i++)
            checkSize++;
        if((checkSize!=1)||((temp[0]!='Y')&&(temp[0]!='N')))
            printf("Invalid input, try again\n");
        else{
            again=temp[0];
            if(again=='Y'){
                printf("Restarting...\n");
                return 0;
            }
            else if(again=='N'){
                printf("Ending game...\n");
                return 1;
            }
        }
    }
    return 1;
}
