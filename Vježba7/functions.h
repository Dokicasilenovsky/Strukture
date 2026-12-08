#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "constants.h"

Command getCommand(char* cmd, char* arg){

    if(strcmp(cmd, "mkdir") == 0 || strcmp(cmd, "md") == 0)
        return CMD_MKDIR;

    if(strcmp(cmd, "cd..") == 0 || (strcmp(cmd, "cd") == 0 && strcmp(arg, "..") == 0))
        return CMD_CD_BACK;

    if(strcmp(cmd, "cd") == 0)
        return CMD_CD;

    if(strcmp(cmd, "dir") == 0 || strcmp(cmd, "ls") == 0)
        return CMD_DIR;

    if(strcmp(cmd, "exit") == 0)
        return CMD_EXIT;

    if(strcmp(cmd, "tree") == 0)
        return CMD_TREE;

    return CMD_UNKNOWN;
}

typedef struct _folder* FolderP;

typedef struct _folder {
    char name[MAX_NAME];
    FolderP next;
    FolderP subdir;
} Folder;

typedef struct _folderStog* FolderStogP;

typedef struct _item {
    char name;
    FolderStogP next;
} FolderStog;

FolderP allocate(){

    FolderP newf = (FolderP)malloc(sizeof(Folder));

    return newf;
}

FolderP createFolder(char* name){

    FolderP newF = allocate();

    if(newF == NULL){
        printf("Allocate Error\n");
        return NULL;
    }

    strcpy(newF->name, name);
    newF->next = NULL;
    newF->subdir = NULL;

    return newF;
}


FolderP initHead(){

    return createFolder("..");
}

FolderP findFolder(FolderP head, char* name){

    FolderP p = head->next;

    while(p != NULL && strcmp(p->name, name) != 0){
        p = p->next;
    }

    return p;
}


int mkdir(FolderP current, char* name){
    
    FolderP head = current;

    while(current->next != NULL && strcmp(current->next->name, name) < 0){
        current = current->next;
    }

    if(current->next != NULL && strcmp(current->next->name, name) == 0){
        printf("Directory %s already exists\n", name);
        return -1;
    }

    FolderP newf = createFolder(name);
    if(newf == NULL){
        return -2;
    }

    newf->subdir = createFolder("..");
    if(newf->subdir == NULL){
        free(newf);
        return -2;
    }

    newf->subdir->subdir = head;

    newf->next = current->next;
    current->next = newf;

    return 0;
}

int printDir(FolderP current){

    FolderP p = current->next;

    if(p == NULL){
        printf("Directory is empty\n");
        return 0;
    }
    printf("\n");

    while(p != NULL){
        printf("%s\n", p->name);
        p = p->next;
    }

    printf("\n");

    return 0;
}

FolderP cd(FolderP current, char* name){

    FolderP f = findFolder(current, name);

    if(f == NULL){
        printf("Directory %s does not exist\n", name);
        return current;
    }

    return f->subdir;
}

FolderP cdBack(FolderP current){

    if(current->subdir == NULL){
        printf("Already in home\n");
        return current;
    }

    return current->subdir;
}

int printPath(FolderP current){

    if(current->subdir == NULL){
        printf("home");
        return 0;
    }

    FolderP parent = current->subdir;
    printPath(parent);

    FolderP p = parent->next;
    while(p != NULL && p->subdir != current){
        p = p->next;
    }

    printf("/%s", p->name);

    return 0;
}

int printTree(FolderP head, int depth){

    FolderP p = head->next;

    printf("\n");

    while(p != NULL){

        for(int i = 0; i < depth; i++){
            printf("\t");
        }
        printf("%s\n", p->name);

        printTree(p->subdir, depth + 1);

        p = p->next;
    }

    printf("\n");

    return 0;
}


int freeFolders(FolderP head){

    FolderP p = head->next;
    free(head);

    while(p != NULL){
        FolderP nextF = p->next;
        freeFolders(p->subdir);
        free(p);
        p = nextF;
    }

    return 0;
}

#endif