#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
//just dont increase ts its only a double
#define MAXCARDS 100
//max length of card name
#define CNAMELENGTH 12
//max length of card description
#define CDESCLENGTH 30
//Which side to print 0 = front 1 = back
int FrontBack = 0;
char cardName[MAXCARDS][CNAMELENGTH];
char cardDesc[MAXCARDS][CDESCLENGTH];
int selectedOption = 1;
int selectedRow = 0;
int finalCardIndex = 0;

//read one line of typing
void readLine(char *text, int size){
    char line[100] = "";
    fgets(line, 100, stdin);
    line[strcspn(line, "\n")] = '\0';
    snprintf(text, size, "%s", line);
}

void printChart(){
    printf("\033[2J\033[H");
    for (int i = 0; i < finalCardIndex; i++){
        if (selectedRow == i){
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
    printf("arrows move, enter selects, q quits\n");
}

//returns the key, arrows come back as A B C D
int listenForKeys(){
    system("stty -icanon -echo");
    int key = getchar();
    if (key == 27){       // arrow keys start with Escape
        getchar();
        key = getchar();  // A, B, C or D
    }
    system("stty icanon echo");
    return key;
}

void editCard(){
    if (finalCardIndex == 0) return; // nothing to edit
    char name[CNAMELENGTH];
    char desc[CDESCLENGTH];
    printf("New name (enter empty = no change): ");
    readLine(name, CNAMELENGTH);
    if (name[0] != '\0') strcpy(cardName[selectedRow], name);
    printf("New desc (enter empty = no change): ");
    readLine(desc, CDESCLENGTH);
    if (desc[0] != '\0') strcpy(cardDesc[selectedRow], desc);
}

void newCard(){
    if (finalCardIndex >= MAXCARDS) return;
    printf("Name: ");
    readLine(cardName[finalCardIndex], CNAMELENGTH);
    if (cardName[finalCardIndex][0] == '\0') return;
    printf("Description: ");
    readLine(cardDesc[finalCardIndex], CDESCLENGTH);
    selectedRow = finalCardIndex;
    finalCardIndex++;
}

void deleteCard(){
    if (selectedRow == finalCardIndex) return;
    for (int i = selectedRow; i < finalCardIndex - 1; i++){
        strcpy(cardName[i], cardName[i + 1]);
        strcpy(cardDesc[i], cardDesc[i + 1]);
    }
    finalCardIndex--;
    if (selectedRow > 0 && selectedRow == finalCardIndex) selectedRow--;
}

void startCards(){
    int order[MAXCARDS];
    for (int i = 0; i < finalCardIndex; i++) order[i] = i;

    // shuffle the numbers
    for (int i = finalCardIndex - 1; i > 0; i--){
        int j = rand() % (i + 1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }

    for (int i = 0; i < finalCardIndex; i++){
        for (FrontBack = 0; FrontBack < 2; FrontBack++){
            printf("\033[2J\033[H");
            if (FrontBack == 0){
                printf("%s\n\npress any key\n", cardName[order[i]]);
            } else {
                printf("%s\n\npress any key\n", cardDesc[order[i]]);
            }
            listenForKeys();
        }
    }
}

int main() {
    srand(time(NULL));
    while (1){
        printChart();
        int key = listenForKeys();

        if (key == 'q' || key == EOF) break;
        if (key == 'A' && selectedRow > 0) selectedRow--;
        if (key == 'B' && selectedRow < finalCardIndex - 1) selectedRow++;
        if (key == 'D' && selectedOption > 1) selectedOption--;
        if (key == 'C' && selectedOption < 4) selectedOption++;
        if (key == '\n'){
            if (selectedOption == 1) editCard();
            if (selectedOption == 2) deleteCard();
            if (selectedOption == 3) newCard();
            if (selectedOption == 4) startCards();
        }
    }
    return 0;
}