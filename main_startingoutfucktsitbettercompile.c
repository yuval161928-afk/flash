#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
//just dont increase ts its only a double
#define MAXCARDS 100
//Change this to change the file to save/load cards form
#define CARDFILE "cards.txt"
//max length of card name
#define CNAMELENGTH 12
//max length of card description
#define CDESCLENGTH 30
//Js some stuff to make arrow keys simpler
#define UP 'A'
#define DOWN 'B'
#define RIGHT 'C'
#define LEFT 'D'

//Which side to print 0 = front 1 = back
int FrontBack = 0;
char cardName[MAXCARDS][CNAMELENGTH];
char cardDesc[MAXCARDS][CDESCLENGTH];
int selectedOption = 1;
int finalCardIndex = 0;
int selectedRow = 0;

void printChart();
int listenForKeys();
void editCard();
void deleteCard();
void newCard();
void startCards();
void readline(char *text, int size);

int main() {
    srand(time(NULL));
    while(1){
        printChart();
        int key = listenForKeys();
        if (key == 'q') break;
        if (key == UP && selectedRow > 0) selectedRow--;
        if (key == DOWN && selectedRow < finalCardIndex - 1) selectedRow++;
        if (key == RIGHT && selectedOption < 4) selectedOption++;
        if (key == LEFT && selectedOption > 1) selectedOption--;
        if (key == '\n'){
            if (selectedOption == 1) editCard();
            if (selectedOption == 2) deleteCard();
            if (selectedOption == 3) newCard();
            if (selectedOption == 4) startCards();
        } 
    }
}
void printChart(){
    system("cls");
    for (int i = 0; i < finalCardIndex; i++){
        if (i == selectedRow){
            printf("%-16s | %-32s <-\n", cardName[i], cardDesc[i]);
        } else {
            printf("%-16s | %-32s\n", cardName[i], cardDesc[i]);
        }
    }
    switch (selectedOption){
        case 1:
            printf("\033[7mEdit\033[0m\tDelete\tNew\tStart\n");
            break;
        case 2:
            printf("Edit\t\033[7mDelete\033[0m\tNew\tStart\n");
            break;
        case 3:
            printf("Edit\tDelete\t\033[7mNew\033[0m\tStart\n");
            break;
        case 4:
            printf("Edit\tDelete\tNew\t\033[7mStart\033[0m\n");
            break;
    }
    printf("Arrow keys to move, enter to select, q to exit");
}
int listenForKeys(){
    int key = _getch();
    if (key == 0 || key == 224){   // arrow keys send two codes
        key = _getch();
        if (key == 72) return 'A'; // up
        if (key == 80) return 'B'; // down
        if (key == 77) return 'C'; // right
        if (key == 75) return 'D'; // left
        return 0;
    }
    if (key == '\r') return '\n';  // Enter
    return key;
}

void editCard(){
    if (finalCardIndex == 0) return;
    char name[CNAMELENGTH];
    char desc[CDESCLENGTH];
    printf("\nNew name (enter empty = no change): ");
    readline(name, CNAMELENGTH);
    if (name[0] != '\0') strcpy(cardName[selectedRow], name);
    printf("New desc (enter empty = no change): ");
    readline(desc, CDESCLENGTH);
    if (desc[0] != '\0') strcpy(cardDesc[selectedRow], desc);
}

void newCard(){
    if(finalCardIndex >= MAXCARDS) return;
    system("cls");
    printf("Name: ");
    readline(cardName[finalCardIndex], CNAMELENGTH);
    if (cardName[finalCardIndex][0] == '\0') return;
    printf("Description: ");
    readline(cardDesc[finalCardIndex], CDESCLENGTH);
    selectedRow = finalCardIndex;
    finalCardIndex++;
}
void deleteCard(){
    if (finalCardIndex == 0) return;
    for (int i = selectedRow; i < finalCardIndex - 1; i++){
        strcpy(cardName[i], cardName[i+1]);
        strcpy(cardDesc[i], cardDesc[i+1]);
    }
    finalCardIndex--;
    if (selectedRow > 0 && selectedRow == finalCardIndex) selectedRow--;
}
void startCards(){
    int order[MAXCARDS];
    for (int i = 0; i < finalCardIndex; i++) order[i] = i;
    for (int i = finalCardIndex - 1; i > 0; i--){
        int j = rand() % (i+1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }
    for (int i = 0; i <finalCardIndex; i++){
        for (FrontBack = 0; FrontBack < 2; FrontBack++){
            printf("\033[2J\033[H");
            if (FrontBack == 0){
                printf("%s\n\npress any key\n", cardName[order[i]]);
            }
            else {
                printf("%s\n\npress any key\n", cardDesc[order[i]]);
            }
            listenForKeys();
        }
    }
}
void readline(char *text, int size){
    char line[100] = "";
    fgets(line, 100, stdin);
    line[strcspn(line, "\n")] = '\0';
    snprintf(text, size, "%s", line);
}