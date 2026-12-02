#include "constants.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

int main(){

    Receipt head = { 0, "", { "", 0, 0, NULL }, NULL };
    int choice = -1;

    readReceipts(&head);

    while (choice != 0) {

        printf("\n1 - Add receipt\n");
        printf("2 - Print one receipt\n");
        printf("3 - Print all receipts\n");
        printf("4 - Search item\n");
        printf("5 - Spending by months\n");
        printf("6 - Delete receipt\n");
        printf("0 - Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
        case 1: 
            addReceipt(&head); 
            break;
        case 2:
            printOneReceipt(&head);
            break;
        case 3: 
            printReceipts(&head); 
            break;
        case 4: 
            searchItem(&head);
            break;
        case 5: 
            spendingByMonths(&head);
            break;
        case 6:
            deleteReceipt(&head);
            break;
        case 0:
            break;
        default:
            printf("Wrong choice!\n");
        }
    }

    freeAll(&head);
    return 0;
}

int readReceipts(ReceiptP head){

    FILE* fp = fopen(RECEIPTS_FILE, "r");
    char fileName[MAX_NAME];
    ReceiptP r;

    if (!fp) {
        printf("Can't open %s\n", RECEIPTS_FILE);
        return -1;
    }

    while (fscanf(fp, " %s", fileName) == 1) {
        r = readReceipt(fileName);
        if (r)
            insertReceipt(head, r);
    }

    fclose(fp);
    return 0;
}

ReceiptP readReceipt(char* fileName){

    FILE* fp = fopen(fileName, "r");
    ReceiptP r;
    char name[MAX_NAME];
    int year, month, day, quantity;
    double price;

    if (!fp) {
        printf("Can't open %s\n", fileName);
        return NULL;
    }

    r = (ReceiptP)malloc(sizeof(Receipt));
    if (!r) {
        fclose(fp);
        return NULL;
    }

    fscanf(fp, "%d-%d-%d", &year, &month, &day);
    r->date = year * 10000 + month * 100 + day;
    strcpy(r->fileName, fileName);
    r->items.next = NULL;
    r->next = NULL;

    while (fscanf(fp, " %[^,], %d, %lf", name, &quantity, &price) == 3)
        insertItem(&r->items, createItem(name, quantity, price));

    fclose(fp);
    return r;
}


ItemP createItem(char* name, int quantity, double price){

    ItemP item = (ItemP)malloc(sizeof(Item));

    if (!item)
        return NULL;

    strcpy(item->name, name);
    item->quantity = quantity;
    item->price = price;
    item->next = NULL;
    return item;
}


void insertItem(ItemP head, ItemP newItem){

    ItemP p = head;

    if (!newItem)
        return;

    while (p->next && p->next->price * p->next->quantity < newItem->price * newItem->quantity)
        p = p->next;

    newItem->next = p->next;
    p->next = newItem;
}


void insertReceipt(ReceiptP head, ReceiptP newReceipt){

    ReceiptP p = head;

    while (p->next && p->next->date <= newReceipt->date)
        p = p->next;

    newReceipt->next = p->next;
    p->next = newReceipt;
}


void addReceipt(ReceiptP head){

    char fileName[MAX_NAME], name[MAX_NAME];
    int year, month, day, count, quantity, i;
    double price;
    FILE* fp;
    ReceiptP r;

    printf("File name: ");
    scanf(" %s", fileName);
    printf("Date (YYYY-MM-DD): ");
    scanf("%d-%d-%d", &year, &month, &day);
    printf("Number of items: ");
    scanf("%d", &count);

    fp = fopen(fileName, "w");
    if (!fp) {
        printf("Can't create %s\n", fileName);
        return;
    }

    fprintf(fp, "%d-%02d-%02d\n", year, month, day);
    for (i = 0; i < count; i++) {
        printf("Item %d (name quantity price): ", i + 1);
        scanf(" %s %d %lf", name, &quantity, &price);
        fprintf(fp, "%s, %d, %.2f\n", name, quantity, price);
    }
    fclose(fp);

    fp = fopen(RECEIPTS_FILE, "a");
    if (fp) {
        fprintf(fp, "%s\n", fileName);
        fclose(fp);
    }

    r = readReceipt(fileName);
    if (r)
        insertReceipt(head, r);
}


void printReceipt(ReceiptP r){

    ItemP i;
    double total = 0;

    printf("%s  %d-%02d-%02d\n", r->fileName, r->date / 10000, r->date / 100 % 100, r->date % 100);
    for (i = r->items.next; i; i = i->next) {
        printf("  %-10s %3d x %6.2f = %6.2f\n", i->name, i->quantity, i->price, i->quantity * i->price);
        total += i->quantity * i->price;
    }
    printf("  Total: %.2f\n", total);
}


void printReceipts(ReceiptP head){

    ReceiptP r;
    int number = 1;

    for (r = head->next; r; r = r->next) {
        printf("\n%d) ", number++);
        printReceipt(r);
    }
}


void listReceipts(ReceiptP head){

    ReceiptP r;
    int number = 1;

    for (r = head->next; r; r = r->next)
        printf("%d) %s\n", number++, r->fileName);
}


void printOneReceipt(ReceiptP head){

    ReceiptP r = head->next;
    int number = 0, n = 1;

    listReceipts(head);
    printf("\nNumber of receipt to print: ");
    scanf("%d", &number);

    while (r && n < number) {
        r = r->next;
        n++;
    }

    if (!r || number <= 0) {
        printf("No receipt with that number!\n");
        return;
    }

    printf("\n");
    printReceipt(r);
}


void searchItem(ReceiptP head){

    char name[MAX_NAME];
    int year, month, day, from, to, quantity = 0;
    double money = 0;
    ReceiptP r;
    ItemP i;

    printf("Item name: ");
    scanf(" %s", name);
    printf("From (YYYY-MM-DD): ");
    scanf("%d-%d-%d", &year, &month, &day);
    from = year * 10000 + month * 100 + day;
    printf("To (YYYY-MM-DD): ");
    scanf("%d-%d-%d", &year, &month, &day);
    to = year * 10000 + month * 100 + day;

    for (r = head->next; r; r = r->next) {
        if (r->date < from || r->date > to)
            continue;
        for (i = r->items.next; i; i = i->next) {
            if (strcmp(i->name, name) == 0) {
                quantity += i->quantity;
                money += i->quantity * i->price;
            }
        }
    }

    printf("%s: bought %d, spent %.2f\n", name, quantity, money);
}


void spendingByMonths(ReceiptP head){

    int year1, month1, year2, month2, from, to;
    double total = 0;
    ReceiptP r;
    ItemP i;

    printf("From (YYYY-MM): ");
    scanf("%d-%d", &year1, &month1);
    printf("To (YYYY-MM): ");
    scanf("%d-%d", &year2, &month2);

    from = year1 * 100 + month1;
    to = year2 * 100 + month2;

    for (r = head->next; r; r = r->next) {
        if (r->date / 100 < from || r->date / 100 > to)
            continue;
        for (i = r->items.next; i; i = i->next)
            total += i->quantity * i->price;
    }

    printf("Spent from %d-%02d to %d-%02d: %.2f\n", year1, month1, year2, month2, total);
}


void deleteReceipt(ReceiptP head){

    ReceiptP p = head, toDelete;
    FILE* fp;
    int number = 0, n = 1;

    printReceipts(head);
    printf("\nNumber of receipt to delete (0 - cancel): ");
    scanf("%d", &number);

    if (number <= 0)
        return;

    while (p->next && n < number) {
        p = p->next;
        n++;
    }

    if (!p->next) {
        printf("No receipt with that number!\n");
        return;
    }

    toDelete = p->next;
    p->next = toDelete->next;

    remove(toDelete->fileName);
    freeReceipt(toDelete);

    fp = fopen(RECEIPTS_FILE, "w");
    if (fp) {
        for (p = head->next; p; p = p->next)
            fprintf(fp, "%s\n", p->fileName);
        fclose(fp);
    }

    printf("Receipt deleted.\n");
}


void freeReceipt(ReceiptP r){

    ItemP i;

    while (r->items.next) {
        i = r->items.next;
        r->items.next = i->next;
        free(i);
    }
    free(r);
}


void freeAll(ReceiptP head){

    ReceiptP r;

    while (head->next) {
        r = head->next;
        head->next = r->next;
        freeReceipt(r);
    }
}
