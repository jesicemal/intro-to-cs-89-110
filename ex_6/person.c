#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "person.h"
#pragma warning (disable:4996)
// This function swaps values referred by i and j 
//in order to reach to Person struct we need to use it first, in this way we can swap between people whlie reaching their information
void swapPersons(void* arr, int i, int j) {
    Person* str_arr = arr;
    Person tmp = str_arr[i];//naming temp variable to use with the swap.
    str_arr[i] = str_arr[j];
    str_arr[j] = tmp;
}
int comparePersonByFirstName(void* arr, int i, int j) {
    Person* str_arr = (Person*)arr; //in order to reach to firstname information we need to reach Person struct, so we use pointers as a bridge for information within the struct.
    return strcmp(str_arr[i].firstName, str_arr[j].firstName);//strcmp always returns numbers bigger or smaller than 0 so we can understand that
//when we need to use swap. it returns 0 if strings are equal, >0 if the first non-matching character in str[i] is greater (in ASCII) than that of str[j].
//and <0 if the first non-matching character in str[i[ is lower (in ASCII) than that of str2. Here we are comapring two strings about firstnames so we need to 
//compare it as a string to one another.
}
int comparePersonByLastName(void* arr, int i, int j) {
    Person* str_arr = (Person*)arr; //in order to reach to lastname information we need to reach Person struct, so we use pointers as a bridge for information within the struct.
    return strcmp(str_arr[i].lastName, str_arr[j].lastName);//strcmp always returns numbers bigger or smaller than 0 so we can understand that
//when we need to use swap. it returns 0 if strings are equal, >0 if the first non-matching character in str[i] is greater (in ASCII) than that of str[j].
//and <0 if the first non-matching character in str[i] is lower (in ASCII) than that of str2. Here we are comapring two strings about lastnames so we need to 
//compare it as a string to one another.
}
int comparePersonByWeight(void* arr, int i, int j) {
    Person* double_arr = (Person*)arr; //in order to reach to weight information we need to reach Person struct, so we use pointers as a bridge for information within the struct.
    if (double_arr[i].weight > double_arr[j].weight) {//We are comparing the weights and because we can possibly get a double as a return we need to compare them 
        //before and make them return integers because our function named as an integer.
        return 1;
    }
    else
        return -1;
}
int comparePersonByHeight(void* arr, int i, int j) {
    Person* int_arr = (Person*)arr;//in order to reach to height information we need to reach Person struct, so we use pointers as a bridge for information within the struct.
    return int_arr[i].height - int_arr[j].height;// we need to get a positive or a negative value as a return and when we extract one from another we will definetely get a 
    //positive, negative or a 0 as a return so we can use it in quicksort. 
}
double calculateBMI(void* arr, int i) {
    Person* double_arr = (Person*)arr;//in order to reach to height and weight information we need to reach Person struct, so we use pointers as a bridge for information within the struct.
    double heightM = (double_arr[i].height) / 100.0;//changing height into metric figure.
    double heightM2 = heightM * heightM;//naming height square
    return (double_arr[i].weight / heightM2);// returning the BMI calculations.
}
int comparePersonByBMI(void* arr, int i, int j) {
    Person* double_arr = (Person*)arr;//in order to reach toheight and weight height and weight information we need to reach Person struct, so we use pointers as a bridge for information within the struct.
    double BMI1 = calculateBMI(arr, i);//Calculating the first person's BMI value.
    double BMI2 = calculateBMI(arr, j);//Calculating the second person's BMI value.
    if (BMI1 > BMI2) {//We are comparing the BMI values and because we can possibly get a double as a return we need to compare them 
        //before and make them return integers because our function named as an integer.
        return 1;
    }
    else
        return-1;
}
int comparePersonByDate(void* arr, int i, int j) {
    Person* int_arrd = (Person*)arr; // in order to reach to information we need to reach Person struct, so we use pointers as a bridge for information within the struct.
    if (int_arrd[i].dateOfBirth.year != int_arrd[j].dateOfBirth.year) {
        return (int_arrd[i].dateOfBirth.year - int_arrd[j].dateOfBirth.year);
    }
    else if (int_arrd[i].dateOfBirth.month != int_arrd[j].dateOfBirth.month) {
        return(int_arrd[i].dateOfBirth.month - int_arrd[j].dateOfBirth.month);
    }
    else
        return(int_arrd[i].dateOfBirth.day - int_arrd[j].dateOfBirth.day);
}
void load(const char* inputFile, Person persons[], int* numOfPersonsPtr) {
    FILE* input = fopen(inputFile, "r");
    if (!input) {
        printf("File not found: %s\n", inputFile);
        return;
    }
    int value = 0;
    char* token = " ";
    char buffer[MAX_STR_LEN];
    while (fgets(buffer, MAX_STR_LEN, input)) {
        token = strtok(buffer, DELIM);
        //*(persons[value].firstName) = token;
        strcpy(persons[*numOfPersonsPtr].firstName, token);
        token = strtok(NULL, DELIM);
        strcpy(persons[*numOfPersonsPtr].lastName, token);
        //*(persons[value].lastName) = token;
        token = strtok(NULL, DELIM);
        (persons[*numOfPersonsPtr].dateOfBirth.day) = atoi(token);
        token = strtok(NULL, DELIM);
        (persons[*numOfPersonsPtr].dateOfBirth.month) = atoi(token);
        token = strtok(NULL, DELIM);
        (persons[*numOfPersonsPtr].dateOfBirth.year) = atoi(token);
        token = strtok(NULL, DELIM);
        persons[*numOfPersonsPtr].height = atoi(token);
        token = strtok(NULL, DELIM);
        persons[*numOfPersonsPtr].weight = atof(token);
        (*numOfPersonsPtr)++;
    }
    if (fclose(input)) {
        printf("Error with closing file: %s\n", inputFile);
        return;
    }

}
void save(const char* outputFile, Person persons[], int numOfPersons) {
    FILE* output = fopen(outputFile, "w");
    if (!output) {
        printf("File not found: %s\n", outputFile);
        return;
    }
    char buffer[MAX_STR_LEN];
    for (int i = 0; i < numOfPersons; i++) {
        fprintf(output, "%s,%s,%d,%d,%d,%d,%.2f\n", persons[i].firstName, persons[i].lastName, persons[i].dateOfBirth.day, persons[i].dateOfBirth.month, persons[i].dateOfBirth.year, persons[i].height, persons[i].weight);
    }
    if (fclose(output)) {
        printf("Error with closing file: %s\n", outputFile);
    }
}