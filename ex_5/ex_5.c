#include <stdlib.h>
#include <string.h>
#include <stdio.h>
//Jesi Cemal U24909403

typedef struct Word {
    char **translations;
    struct Word *next;
} Word;

typedef struct Dictionary {
    char **languages;
    int numOfLanguages;
    Word *wordList;
} Dictionary;

void printMenu() {
    printf("Welcome to the dictionaries manager!\n");
    printf("Choose an option:\n");
    printf("1. Create a new dictionary.\n");
    printf("2. Add a word to a dictionary.\n");
    printf("3. Delete a word from a dictionary.\n");
    printf("4. Find a word in a dictionary.\n");
    printf("5. Delete a dictionary.\n");
    printf("6. Exit.\n");
}

void freeWordList(Word *head, int numOfLangs) {
    while (head != NULL) {
        Word *next = head->next;
        if (head->translations != NULL) {
            for (int j = 0; j < numOfLangs; ++j) {
                free(head->translations[j]);
            }
            free(head->translations);
        }
        free(head);
        head = next;
    }
}

void freeDictionaryContents(Dictionary *dict) {
    freeWordList(dict->wordList, dict->numOfLanguages);
    if (dict->languages != NULL) {
        for (int j = 0; j < dict->numOfLanguages; ++j) {
            free(dict->languages[j]);
        }
        free(dict->languages);
    }
    dict->wordList = NULL;
    dict->languages = NULL;
    dict->numOfLanguages = 0;
}

int main() {
    struct Dictionary *ptrDict = NULL;
    struct Dictionary *ptrNewDict = NULL;
    struct Word *ptrWord = NULL;
    int numberOfDicts = 0;
    int selectedDictionaryIndex = -1;
    int x = 0;

    printMenu();
    ptrDict = (struct Dictionary *) malloc(sizeof(struct Dictionary) * 1);
    if (ptrDict == NULL) {
        printf("The creation of the dictionary has failed!\n");
        return EXIT_FAILURE;
    }

    while (x != 6) {
        if (scanf("%d", &x) != 1) {
            break;
        }
        switch (x) {
            case 1: {
                if (numberOfDicts > 0) {
                    struct Dictionary *tmp = (struct Dictionary *) realloc(ptrDict, sizeof(struct Dictionary) * (numberOfDicts + 1));
                    if (tmp == NULL) {
                        printf("The creation of the dictionary has failed!\n");
                        free(ptrDict);
                        return EXIT_FAILURE;
                    }
                    ptrDict = tmp;
                }
                (ptrDict + numberOfDicts)->languages = NULL;
                printf("Define a new dictionary:\n");

                char *entry = malloc(sizeof(char));
                char letterIn;
                int letterCounter = 0;
                scanf(" %c", &letterIn);
                while (letterIn != '\n') {
                    letterCounter++;
                    entry = realloc(entry, (letterCounter + 1) * sizeof(char));
                    entry[letterCounter - 1] = letterIn;
                    if (scanf("%c", &letterIn) != 1) break;
                }
                entry[letterCounter] = '\0';

                // Parsing string by ",":
                char *element = strtok(entry, ",");
                int numOfLangs = 0;
                int i = 0;
                while (element != NULL) {
                    numOfLangs++;
                    if (numOfLangs == 1)
                        (ptrDict + numberOfDicts)->languages = malloc(sizeof(char *));
                    else
                        (ptrDict + numberOfDicts)->languages = realloc((ptrDict + numberOfDicts)->languages,
                                                                       sizeof(char *) * numOfLangs);

                    if ((ptrDict + numberOfDicts)->languages == NULL) {
                        printf("The creation of the dictionary has failed!\n");
                        free(entry);
                        free(ptrDict);
                        return EXIT_FAILURE;
                    }
                    (ptrDict + numberOfDicts)->languages[i] = malloc(strlen(element) + 1);
                    strcpy((ptrDict + numberOfDicts)->languages[i], element);
                    i++;
                    element = strtok(NULL, ",");
                }

                (ptrDict + numberOfDicts)->numOfLanguages = numOfLangs;
                (ptrDict + numberOfDicts)->wordList = NULL;
                numberOfDicts++;
                free(entry);
                printf("The dictionary has been created successfully!\n");
                printMenu();
                break;
            }
            case 2:
                if (numberOfDicts > 0) {
                    printf("Choose a dictionary:\n");
                    for (int i = 0; i < numberOfDicts; ++i) {
                        printf("%d. ", i + 1);
                        int numOfLangs = (ptrDict + i)->numOfLanguages;
                        for (int j = 0; j < numOfLangs; ++j) {
                            if (j == numOfLangs - 1) {
                                printf("%s\n", (ptrDict + i)->languages[j]);
                            } else {
                                printf("%s,", (ptrDict + i)->languages[j]);
                            }
                        }
                    }
                    int dictIndex = 0;
                    scanf("%d", &dictIndex);
                    selectedDictionaryIndex = dictIndex - 1;
                    printf("Enter a word in ");
                    int numOfLang = (ptrDict + selectedDictionaryIndex)->numOfLanguages;
                    for (int j = 0; j < numOfLang; ++j) {
                        if (j == numOfLang - 1) {
                            printf("%s:\n", (ptrDict + selectedDictionaryIndex)->languages[j]);
                        } else {
                            printf("%s,", (ptrDict + selectedDictionaryIndex)->languages[j]);
                        }
                    }

                    ptrWord = (struct Word *) malloc(sizeof(struct Word));
                    if (ptrWord == NULL) {
                        printf("The addition of the word has failed!\n");
                        return EXIT_FAILURE;
                    }
                    ptrWord->translations = NULL;
                    ptrWord->next = NULL;

                    if ((ptrDict + selectedDictionaryIndex)->wordList == NULL) {
                        (ptrDict + selectedDictionaryIndex)->wordList = ptrWord;
                    } else {
                        struct Word *ptrLastWord = (ptrDict + selectedDictionaryIndex)->wordList;
                        while (ptrLastWord->next != NULL) {
                            ptrLastWord = ptrLastWord->next;
                        }
                        ptrLastWord->next = ptrWord;
                    }

                    char *entry = malloc(sizeof(char));
                    char letterIn;
                    int letterCounter = 0;
                    scanf(" %c", &letterIn);
                    while (letterIn != '\n') {
                        letterCounter++;
                        entry = realloc(entry, (letterCounter + 1) * sizeof(char));
                        entry[letterCounter - 1] = letterIn;
                        if (scanf("%c", &letterIn) != 1) break;
                    }
                    entry[letterCounter] = '\0';

                    char *element = strtok(entry, ",");
                    int numOfTranslation = 0;
                    int i = 0;
                    while (element != NULL) {
                        numOfTranslation++;
                        if (numOfTranslation == 1)
                            ptrWord->translations = malloc(sizeof(char *));
                        else
                            ptrWord->translations = realloc(ptrWord->translations,
                                                            sizeof(char *) * numOfTranslation);

                        if (ptrWord->translations == NULL) {
                            printf("The addition of the word has failed!\n");
                            free(entry);
                            free(ptrWord);
                            return EXIT_FAILURE;
                        }
                        ptrWord->translations[i] = malloc(strlen(element) + 1);
                        strcpy(ptrWord->translations[i], element);
                        i++;
                        element = strtok(NULL, ",");
                    }
                    free(entry);
                    printf("The word has been added successfully!\n");
                    printMenu();
                } else {
                    printf("This option is not available right now, try again:\n");
                }
                break;
            case 3:
                if (numberOfDicts > 0) {
                    printf("Choose a dictionary:\n");
                    for (int i = 0; i < numberOfDicts; ++i) {
                        printf("%d. ", i + 1);
                        int numOfLangs = (ptrDict + i)->numOfLanguages;
                        for (int j = 0; j < numOfLangs; ++j) {
                            if (j == numOfLangs - 1) {
                                printf("%s\n", (ptrDict + i)->languages[j]);
                            } else {
                                printf("%s,", (ptrDict + i)->languages[j]);
                            }
                        }
                    }
                    int dictIndex = 0;
                    scanf("%d", &dictIndex);
                    selectedDictionaryIndex = dictIndex - 1;
                    if ((ptrDict + selectedDictionaryIndex)->wordList != NULL) {
                        printf("Enter a word in %s:\n", (ptrDict + selectedDictionaryIndex)->languages[0]);
                        char *sourceWord = malloc(sizeof(char));
                        char letterIn;
                        int letterCounter = 0;
                        scanf(" %c", &letterIn);
                        while (letterIn != '\n') {
                            letterCounter++;
                            sourceWord = realloc(sourceWord, (letterCounter + 1) * sizeof(char));
                            sourceWord[letterCounter - 1] = letterIn;
                            if (scanf("%c", &letterIn) != 1) break;
                        }
                        sourceWord[letterCounter] = '\0';

                        printf("Are you sure? (y/n)\n");
                        char answer;
                        scanf(" %c", &answer);
                        if (answer == 'y') {
                            int k = 0;
                            int numOfLangs = (ptrDict + selectedDictionaryIndex)->numOfLanguages;
                            struct Word *ptr_previousWord = (ptrDict + selectedDictionaryIndex)->wordList;
                            ptrWord = (ptrDict + selectedDictionaryIndex)->wordList;
                            while (ptrWord != NULL && strcmp(sourceWord, ptrWord->translations[0]) != 0) {
                                ptr_previousWord = ptrWord;
                                ptrWord = ptrWord->next;
                                ++k;
                            }
                            if (ptrWord == NULL) {
                                printf("The deletion of the word has failed!\n");
                            } else {
                                if (k == 0) {
                                    (ptrDict + selectedDictionaryIndex)->wordList = ptrWord->next;
                                } else {
                                    ptr_previousWord->next = ptrWord->next;
                                }
                                for (int j = 0; j < numOfLangs; ++j) {
                                    free(ptrWord->translations[j]);
                                }
                                free(ptrWord->translations);
                                free(ptrWord);
                                printf("The word has been deleted successfully!\n");
                            }
                            printMenu();
                        } else {
                            printf("The deletion of the word has been canceled.\n");
                            printMenu();
                        }
                        free(sourceWord);
                    } else {
                        printf("This option is not available right now, try again:\n");
                    }
                } else {
                    printf("This option is not available right now, try again:\n");
                }
                break;
            case 4:
                if (numberOfDicts > 0) {
                    printf("Choose a dictionary:\n");
                    for (int i = 0; i < numberOfDicts; ++i) {
                        printf("%d. ", i + 1);
                        int numOfLangs = (ptrDict + i)->numOfLanguages;
                        for (int j = 0; j < numOfLangs; ++j) {
                            if (j == numOfLangs - 1) {
                                printf("%s\n", (ptrDict + i)->languages[j]);
                            } else {
                                printf("%s,", (ptrDict + i)->languages[j]);
                            }
                        }
                    }
                    int dictIndex = 0;
                    scanf("%d", &dictIndex);
                    selectedDictionaryIndex = dictIndex - 1;
                    printf("Enter a word in %s:\n", (ptrDict + selectedDictionaryIndex)->languages[0]);

                    char *sourceWord = malloc(sizeof(char));
                    char letterIn;
                    int letterCounter = 0;
                    scanf(" %c", &letterIn);
                    while (letterIn != '\n') {
                        letterCounter++;
                        sourceWord = realloc(sourceWord, (letterCounter + 1) * sizeof(char));
                        sourceWord[letterCounter - 1] = letterIn;
                        if (scanf("%c", &letterIn) != 1) break;
                    }
                    sourceWord[letterCounter] = '\0';

                    if ((ptrDict + selectedDictionaryIndex)->wordList != NULL) {
                        struct Word *ptr_word = (ptrDict + selectedDictionaryIndex)->wordList;
                        while (ptr_word != NULL && strcmp(sourceWord, ptr_word->translations[0]) != 0) {
                            ptr_word = ptr_word->next;
                        }
                        if (ptr_word == NULL) {
                            printf("There are no translations for \"%s\" in this dictionary.\n", sourceWord);
                        } else {
                            int numOfLangs = (ptrDict + selectedDictionaryIndex)->numOfLanguages;
                            printf("The translations are:\n");
                            for (int j = 1; j < numOfLangs; ++j) {
                                if (j == numOfLangs - 1) {
                                    printf("%s: %s\n", (ptrDict + selectedDictionaryIndex)->languages[j], ptr_word->translations[j]);
                                } else {
                                    printf("%s: %s, ", (ptrDict + selectedDictionaryIndex)->languages[j], ptr_word->translations[j]);
                                }
                            }
                        }
                    } else {
                        printf("There are no translations for \"%s\" in this dictionary.\n", sourceWord);
                    }
                    free(sourceWord);
                    printMenu();
                } else {
                    printf("This option is not available right now, try again:\n");
                }
                break;
            case 5:
                if (numberOfDicts > 0) {
                    printf("Choose a dictionary:\n");
                    for (int i = 0; i < numberOfDicts; ++i) {
                        printf("%d. ", i + 1);
                        int numOfLangs = (ptrDict + i)->numOfLanguages;
                        for (int j = 0; j < numOfLangs; ++j) {
                            if (j == numOfLangs - 1) {
                                printf("%s\n", (ptrDict + i)->languages[j]);
                            } else {
                                printf("%s,", (ptrDict + i)->languages[j]);
                            }
                        }
                    }
                    int dictIndex = 0;
                    scanf("%d", &dictIndex);
                    selectedDictionaryIndex = dictIndex - 1;
                    printf("Are you sure? (y/n)\n");
                    char answer;
                    scanf(" %c", &answer);
                    if (answer == 'y') {
                        if (numberOfDicts == 1) {
                            freeDictionaryContents(&ptrDict[0]);
                            numberOfDicts--;
                        } else {
                            ptrNewDict = (struct Dictionary *) malloc(sizeof(struct Dictionary) * (numberOfDicts - 1));
                            if (ptrNewDict == NULL) {
                                printf("The deletion of the dictionary has failed!\n");
                                return EXIT_FAILURE;
                            }
                            int k = 0;
                            for (int i = 0; i < numberOfDicts; ++i) {
                                if (i != selectedDictionaryIndex) {
                                    ptrNewDict[k] = ptrDict[i];
                                    ++k;
                                } else {
                                    freeDictionaryContents(&ptrDict[i]);
                                }
                            }
                            free(ptrDict);
                            ptrDict = ptrNewDict;
                            ptrNewDict = NULL;
                            numberOfDicts--;
                        }
                        printf("The dictionary has been deleted successfully!\n");
                    } else {
                        printf("The deletion of the dictionary has been canceled.\n");
                    }
                    printMenu();
                } else {
                    printf("This option is not available right now, try again:\n");
                }
                break;
            case 6:
                printf("Bye!\n");
                for (int i = 0; i < numberOfDicts; ++i) {
                    freeDictionaryContents(&ptrDict[i]);
                }
                free(ptrDict);
                break;
            default:
                printf("Wrong option, try again:\n");
                break;
        }
    }
    return 0;
}