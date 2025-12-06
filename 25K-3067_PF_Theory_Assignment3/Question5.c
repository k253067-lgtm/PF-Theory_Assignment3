#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **strings;
int arrsize = 0;
int capacity = 0;

void printAll(){
	int i=0;
    for(i ; i < arrsize; i++)
        printf("%d. %s\n", i, strings[i]);
}

void insertLine(int index, char *text){
    if(arrsize == capacity){
        capacity += 5;
        strings = (char **)realloc(strings, capacity * sizeof(char *));
    }

    memmove(&strings[index+1], &strings[index], (arrsize - index) * sizeof(char *));
    
    strings[index] = (char *)malloc(strlen(text) + 1);
    strcpy(strings[index], text);

    arrsize++;
}

void deleteLine(int index){
    if(index < 0 || index >= arrsize) return;

    free(strings[index]);
    memmove(&strings[index], &strings[index+1], (arrsize - index - 1) * sizeof(char *));
    arrsize--;
}

void shrinkToFit(){
    strings = (char **)realloc(strings, arrsize * sizeof(char *));
    capacity = arrsize;
}

void saveFile(char *name){
    FILE *f = fopen(name, "w");
    if(!f) return;
    int i=0;
    for(i ; i < arrsize; i++)
        fprintf(f, "%s\n", strings[i]);
    fclose(f);
}

void loadFile(char *name){
    FILE *f = fopen(name,"r");
    if(!f){
	return;
	} 
	int i = 0;
    for(i; i < arrsize; i++) free(strings[i]);
    free(strings);

    arrsize = 0;
    capacity = 5;
    strings = (char **)malloc(capacity * sizeof(char *));

    char buf[300];
    while(fgets(buf, 300, f)){
        buf[strcspn(buf,"\n")] = '\0';
        if(arrsize == capacity){
            capacity += 5;
            strings = (char **)realloc(strings, capacity * sizeof(char *));
        }
        strings[arrsize] = (char *)malloc(strlen(buf) + 1);
        strcpy(strings[arrsize], buf);
        arrsize++;
    }
    fclose(f);
}

void freeAll(){
	int i = 0;
    for( i;i < arrsize; i++)
        free(strings[i]);
    free(strings);
}

int main(){
    capacity = 5;
    strings = (char **)malloc(capacity * sizeof(char *));

    printf("Enter initial number of lines: ");
    scanf("%d", &arrsize); getchar();

    if(arrsize > capacity){
        capacity = arrsize;
        strings = (char **)realloc(strings, capacity * sizeof(char *));
    }

    char temp[300];

    printf("Enter lines:\n");
    int i = 0;
    for( i;i < arrsize; i++){
        fgets(temp, 300, stdin);
        temp[strcspn(temp, "\n")] = 0;
        strings[i] = (char *)malloc(strlen(temp) + 1);
        strcpy(strings[i], temp);
    }

    int choice;
    while(1){
        printf("1. Insert line\n");
        printf("2. Delete line\n");
        printf("3.Print all\n");
        printf("4.Save to file\n");
        printf("5.Load from file\n");
        printf("6.Shrink to fit\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice); getchar();

        if(choice == 1){
            int idx;
            printf("Index to insert: ");
            scanf("%d", &idx); getchar();

            printf("Enter text: ");
            fgets(temp,300,stdin);
            temp[strcspn(temp,"\n")] = 0;

            insertLine(idx, temp);
        }
        else if(choice == 2){
            int idx;
            printf("Index to delete: ");
            scanf("%d",&idx); getchar();
            deleteLine(idx);
        }
        else if(choice == 3){
            printAll();
        }
        else if(choice == 4){
            printf("File name: ");
            fgets(temp,300,stdin);
            temp[strcspn(temp,"\n")] = 0;
            saveFile(temp);
        }
        else if(choice == 5){
            printf("File name: ");
            fgets(temp,300,stdin);
            temp[strcspn(temp,"\n")] = 0;
            loadFile(temp);
        }
        else if(choice == 6){
            shrinkToFit();
        }
        else if(choice == 7){
            break;
        }
        else{
            printf("Invalid choice.\n");
        }
    }

    freeAll();

    return 0;
}

