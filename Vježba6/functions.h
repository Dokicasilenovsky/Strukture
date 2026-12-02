#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "constants.h"

typedef struct _item* ItemP;
typedef struct _item {
    char name[MAX_NAME];
    int quantity;
    double price;
    ItemP next;
} Item;

typedef struct _receipt* ReceiptP;

typedef struct _receipt {
    int date;
    char fileName[MAX_NAME];
    Item items;
    ReceiptP next;
} Receipt;

int readReceipts(ReceiptP head);
ReceiptP readReceipt(char* fileName);
ItemP createItem(char* name, int quantity, double price);
void insertItem(ItemP head, ItemP newItem);
void insertReceipt(ReceiptP head, ReceiptP newReceipt);

void addReceipt(ReceiptP head);
void printReceipt(ReceiptP r);
void printReceipts(ReceiptP head);
void listReceipts(ReceiptP head);
void printOneReceipt(ReceiptP head);
void searchItem(ReceiptP head);
void spendingByMonths(ReceiptP head);
void deleteReceipt(ReceiptP head);

void freeReceipt(ReceiptP r);
void freeAll(ReceiptP head);

#endif
