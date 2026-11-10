#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Number* Position;

typedef struct Number{

    double number;
    Position next;

}Number;

Position init();
int push(Position head, double number);
int pop(Position head, double* number);
int calculate(Position head, char operation);
int readFile(Position head);
void freeStack(Position head);

Position init(){

    Position ele = (Position)malloc(sizeof(Number));

    if(!ele){
        printf("Allocation failed error.\n");
        return NULL;
    }

    ele->number = 0;
    ele->next = NULL;

    return ele;
}

int push(Position head, double number){

    Position newElement = init();

    if(!newElement)
        return -1;

    newElement->number = number;
    newElement->next = head->next;
    head->next = newElement;

    return 0;
}

int pop(Position head, double* number){

    Position temp = head->next;

    if(temp == NULL){
        printf("Error attempt to pop from empty stack.\n");
        return -5;
    }

    *number = temp->number;
    head->next = temp->next;
    free(temp);

    return 0;
}

int calculate(Position head, char operation){

    double a = 0, b = 0;

    if(pop(head, &b) != 0 || pop(head, &a) != 0){
        printf("Postfix isn't correct!\n");
        return -4;
    }

    switch(operation){
        case '+': return push(head, a + b);
        case '-': return push(head, a - b);
        case '*': return push(head, a * b);
        case '/':
            if(b == 0){
                printf("Division by zero error.\n");
                return -6;
            }
            return push(head, a / b);
    }

    return -4;
}

int readFile(Position head){

    FILE* fp = fopen("tekst.txt","r");
    if(fp == NULL){
        printf("Opening file error.\n");
        return -2;
    }

    char buffer[100];
    int status = 0;

    while(fscanf(fp, "%99s", buffer) == 1){

        if((buffer[0] == '-' && isdigit(buffer[1])) || isdigit(buffer[0])){
            status = push(head, atof(buffer));
        }
        else if(strlen(buffer) == 1 && strchr("+-*/", buffer[0])){
            status = calculate(head, buffer[0]);
        }
        else{
            printf("Invalid character '%s' in postfix.\n", buffer);
            status = -4;
        }

        if(status != 0){
            fclose(fp);
            return status;
        }
    }

    fclose(fp);

    return 0;
}

void freeStack(Position head){

    double temp = 0;

    while(head->next != NULL)
        pop(head, &temp);
}

int main(){

    Position head = init();
    double result = 0;

    if(!head)
        return -1;

    if(readFile(head) == 0){

        if(head->next == NULL){
            printf("The file is empty error.\n");
        }
        else{
            pop(head, &result);

            if(head->next != NULL)
                printf("Postfix isn't correct!\n");
            else
                printf("Result: %.2lf\n", result);
        }
    }

    freeStack(head);
    free(head);

    return 0;
}