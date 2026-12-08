// napravit sustav direktorija;
// napravit mkdir naredbu
// napravit cd naredbu
// napravit naredbu cd ..
// napravit naredbu tree (ispisuju se svi direktoriji unutar nekog direktorija(ukljucuje i direktorije tih direktorija))
// exit

//mihi dodatak ls i rmdir


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "functions.h"
#include "constants.h"

int main(){

    FolderP home = initHead();
    if(home == NULL){
        return -1;
    }

    FolderP current = home;

    char line[MAX_LINE];
    char cmd[MAX_NAME];
    char arg[MAX_NAME];
    int count = 0;
    Command command = CMD_UNKNOWN;

    printf("Hello there, welcome to Mihael Purar directory system, try it out\n");

    while(command != CMD_EXIT){

        printPath(current);
        printf("> ");

        if(fgets(line, MAX_LINE, stdin) == NULL){
            break;
        }

        strcpy(arg, "");
        count = sscanf(line, "%49s %49s", cmd, arg);

        if(count < 1){
            continue;
        }

        command = getCommand(cmd, arg);

        switch (command){

            case CMD_MKDIR:
                if(count < 2){
                    printf("Usage: mkdir <name>\n");
                }
                else{
                    mkdir(current, arg);
                }
                break;
            
            
            case CMD_CD:
                if(count < 2){
                    printf("Usage: cd <name>\n");
                }
                else{
                    current = cd(current, arg);
                }
                break;

            case CMD_CD_BACK:
                current = cdBack(current);
                break;

            case CMD_DIR:
                printDir(current);
                break;

            case CMD_EXIT:
                printf("Byeeeeeeeee\n");
                break;

            case CMD_TREE:
                printTree(current, 0);
                break;

            default:
                printf("Unknown command: %s\n", cmd);
                break;

        }


    }


    freeFolders(home);

    return 0;
}