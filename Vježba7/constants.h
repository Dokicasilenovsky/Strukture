#ifndef CONSTANTS_H
#define CONSTANTS_H

#define MAX_NAME 50
#define MAX_LINE 100

typedef enum {
    CMD_UNKNOWN = 0,
    CMD_MKDIR = 1,
    CMD_CD = 2,
    CMD_CD_BACK = 3,
    CMD_DIR = 4,
    CMD_EXIT = 5,
    CMD_TREE = 6
} Command;

#endif