#include <stdio.h>
#include <math.h>
#include <string.h>
//this function firstly separates the hint from words afterwards turns words into an array then with help of bubble sort compares the letters and creates the list.
int everythingabtwrds(char options[], char wordsArr[][20]) {
    char* hint = strtok(options, ":");
    char* words = strtok(NULL, ":");
    int counter = 0;
    char* word = strtok(words, ",");
    while (word != NULL) {
        strcpy(wordsArr[counter], word);
        word = strtok(NULL, ",");
        counter++;
    }
    int sizeofword = counter;
    int i, j;
    char tmp[21] = "";
    for (i = 0; i < sizeofword; i++)
    {
        for (j = 0; j < sizeofword - 1; j++)
        {
            if (strcmp(wordsArr[j], wordsArr[j + 1]) > 0)
            {
                strcpy(tmp, wordsArr[j]);
                strcpy(wordsArr[j], wordsArr[j + 1]);
                strcpy(wordsArr[j + 1], tmp);
            }
        }
    }
    int n = 0;
    int userSelection = 0;
    printf("choose an option:\n");
    for (n; n < sizeofword; n++) {
        printf("%d: %s\n", n + 1, wordsArr[n]);
    }
    scanf("%d", &userSelection);
    //returns the index of the array.
    return userSelection - 1;
}
//this function creates the "gilayon of the game", we use it down and increase the mistakes and print the right structure.
int gameAppearance(int x, char* selectedWord[])
{
    switch (x) {
    case 0:
        printf(" _________________\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|________________|\n");
        break;
    case 1:
        printf(" _________________\n");
        printf("|                |\n");
        printf("|  **            |\n");
        printf("|  **            |\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|________________|\n");
        break;
    case 2:
        printf(" _________________\n");
        printf("|                |\n");
        printf("|  **        **  |\n");
        printf("|  **        **  |\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|________________|\n");
        break;
    case 3:
        printf(" _________________\n");
        printf("|  --            |\n");
        printf("|  **        **  |\n");
        printf("|  **        **  |\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|________________|\n");
        break;
    case 4:
        printf(" _________________\n");
        printf("|  --        --  |\n");
        printf("|  **        **  |\n");
        printf("|  **        **  |\n");
        printf("|                |\n");
        printf("|                |\n");
        printf("|________________|\n");
        break;
    case 5:
        printf(" _________________\n");
        printf("|  --        --  |\n");
        printf("|  **        **  |\n");
        printf("|  **        **  |\n");
        printf("|                |\n");
        printf("| \\/\\/\\/\\/\\/\\/\\  |\n");
        printf("|________________|\n");
        printf("The word is %s, GAME OVER!\n", selectedWord);
        exit(0);
    }
    return 0;
}
//this function is about everything game. it controls the array of word and it letters and changes the scratches to words and hides the guessed letters.
void game(char* selectedWord, char* hint, int hc) {
    int check = 0; //check if the letter exists in the word
    int control = 0;//checking the hint question.
    int winner = 0;//controls winner.
    int general_control = 1; // If the letter is already used.
    int guess_count = 1;//if we guess some letter this will count, it starts from 1 because I just automaticly added space to array if user writes something more than 1 word.
    char letter = 'V';
    int mistakes = 0;//this controls the mistakes we send this value to gameAppearance function.
    char guessed[25] = { '\0' }; //guessed letters array
    char stateGame[21] = { '\0' };
    char* hinter;//points the hint that the programme found before, in order to use it here.
    int lengthOfWord = strlen(selectedWord);//length of the selected word that user chose at first.
    hinter = (char*)malloc(hc * sizeof(char)); //avoiding problems of hinting while printing.
    strncpy(hinter, hint, hc);
    guessed[0] = ' ';//I just added space directly to array with this method, user don't need to guess the space if it is added until ",".
    //this while loop will work while mistakes are smaller than 6 because we have 5 phases in game and in 5th phase game will finish and we will have a loser.
    while (mistakes < 6) {
        winner = 1;
        for (int i = 0; i < lengthOfWord; i++) {
            if (strchr(guessed, selectedWord[i]) == NULL) //checking if the string contains the character
            {
                winner = 0;
            }
        }
        //We are printing the last structure to winner.
        if (winner) {
            gameAppearance(mistakes, &selectedWord[0]);
            printf("The word is %s, good job!\n", selectedWord);
            exit(0);
        }
        //here we create the scratches.
        for (int i = 0; i < lengthOfWord; i++)
        {
            if (selectedWord[i] == ' ') {//printing space if user wrote more than 1 word until ",".

                stateGame[i] = ' ';
            }
            else {
                if (strchr(guessed, selectedWord[i]) != NULL) //checking if the string contains the character.
                {
                    stateGame[i] = selectedWord[i];

                }
                else//if letter is not the letter we are looking for we will print scratch.
                    stateGame[i] = '_';//in that index of the seelected word array continue printing scratch.
            }
        }
        check = 0;
        //if there is a mistake this will send to function the mistakes and we will have the new shape of the game.
        gameAppearance(mistakes, &selectedWord[0]);
        printf("%s\n", stateGame);
        if (control == 0) {//if we use the clue this message will be erased by control=1 down in hint creating part.
            printf("do you want a clue? press -> *\n");
        }
        printf("The letters that you already tried:");
        int k;
        //printing the letters that we tried to the pragramme.
        for (k = 1; k < guess_count; k++) {
            printf(" %c", guessed[k]);// we will print the letter to the guessed one.
            if (k != guess_count - 1)
                printf(",");
        }
        printf("\n");
        printf("please choose a letter:\n");
        scanf(" %c", &letter);

        for (int i = 0; i < strlen(guessed); i++) {//we will control if the letter is used or not.
            if (guessed[i] == letter) {
                printf("You already tried that letter.\n");
                general_control = 0;
                break;
            }
            else {
                general_control = 1;
            }
        }
        if (general_control) {
            //printing the hint if user enters "*".
            if (letter == '*')
            {
                if (control == 0) {
                    printf("the clue is: ");
                    for (int i = 0; i < hc; i++)
                    {
                        printf("%c", hinter[i]);
                    }
                    printf(".");
                    printf("\n");
                    control = 1;
                }
            }
            else {
                guessed[guess_count] = letter;//in that index of the guessed is equal to letter.
                guess_count++;//will go thorugh every index of the word
                int charCheck = 0;
                if (strchr(selectedWord, letter) != NULL) //checking if the string contains the character.
                {
                    charCheck = 1;
                }
                else {//if it is not true we will increase the mistakes by one and will have the new game structure.
                    mistakes++;
                }
            }
        }

    }
    free(hinter);
}
void hangman() {
    char options[335] = { '\0' };//max allowed array size.maximum 15 words with maximum 20 letters and hint which is also maximum 20 letters with also ": ,".
    char wordsArr[15][20] = { '\0' };//size 2 dimensional, maximum 15 words with maximum 20 letters
    printf("Enter your words:\n");
    scanf("%[^\n]", options);
    char hint[20];//max char size of hint.
    int hint_count = 0;//finding and saving the hint.
    int i;
    for (i = 0; i < strlen(options); i++) {//till ":" will be our hint
        if (options[i] != ':') {
            hint_count++;//will go through every letter of hint and memorize it.
            hint[i] = options[i];
        }
        else
            break;
    }
    int indexWord = everythingabtwrds(options, wordsArr);//index word is equal to what we will get from the function which is the index of the selected word by user in array.
    game(&wordsArr[indexWord][0], &hint[0], hint_count); //what we will send to the game in order to continue playing.
}
int main() {
    hangman();
}