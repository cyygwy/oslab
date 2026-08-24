#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <testkit.h>
#include "labyrinth.h"

void printUsage();
void printmap(Labyrinth *labyrinth);

int main(int argc, char *argv[]) {
    // TODO: Implement this function
    char *mapFile = NULL;
    char *playerId = NULL;
    char *moveDirection = NULL;
    bool version = false;

    // testkit 会把可执行路径塞进 argv[0]，同时测试数组里又带了一份程序名，
    // 于是 argv[1] 也可能是程序名，解析起点需要跳过它
    int i = 1;
    if (argc >= 2 && strcmp(argv[0], argv[1]) == 0) {
        i = 2;
    }
    for (; i < argc; i++) {
        if (strcmp(argv[i], "--map") == 0 || strcmp(argv[i], "-m") == 0) {
            if (i + 1 >= argc || argv[i + 1][0] == '-') {
                printUsage();
                return 1;   // 后面没值，或下一个又是选项 → 报错
            }
            mapFile = argv[++i];
        } else if (strcmp(argv[i], "--player") == 0 || strcmp(argv[i], "-p") == 0) {
            if (i + 1 >= argc || argv[i + 1][0] == '-') {
                printUsage();
                return 1;   // 后面没值，或下一个又是选项 → 报错
            }
            playerId = argv[++i];
        } else if (strcmp(argv[i], "--move") == 0) {
            if (i + 1 >= argc || argv[i + 1][0] == '-') {
                return 1;   // 后面没值，或下一个又是选项 → 报错
            }
            moveDirection = argv[++i];
        } else if (strcmp(argv[i], "--version") == 0) {
            version = true;
        } else {
            printUsage();
            return 1;
        }
        // TODO: 别忘了处理 "值缺失"：比如 --map 是最后一个参数，后面没值了
    }
    // 之后往下走
    if (version) {
        // 只有 --version 一个选项（其余都是 NULL）才成功
        if (mapFile == NULL && playerId == NULL && moveDirection == NULL) {
            printf("%s\n", VERSION_INFO);
            return 0;
        }
        return 1;
    }
    if (mapFile == NULL || playerId == NULL) {
        printUsage();
        return 1;
    }
    Labyrinth *labyrinth = malloc(sizeof(Labyrinth));
    bool mapLoaded = loadMap(labyrinth, mapFile);
    if (!mapLoaded) {
        printf("Failed to load map from %s\n", mapFile);
        free(labyrinth);
        return 1;
    }
    if(!isConnected(labyrinth)){
        printf("The labyrinth is not connected.\n");
        free(labyrinth);
        return 1;
    }

    if (isValidPlayer(playerId[0])){
        if (moveDirection) {
            bool moved = movePlayer(labyrinth, playerId[0], moveDirection);
            if (!moved) {
                printf("Failed to move player %s in direction %s\n", playerId, moveDirection);
                free(labyrinth);
                return 1;
            }
            else{
                saveMap(labyrinth, mapFile);
            }
            printmap(labyrinth);
        }
        else {
            printmap(labyrinth);
        }
        
    } else {
        printf("Invalid player ID: %s\n", playerId);
        free(labyrinth);
        return 1;
    }

    return 0;
}
void printmap(Labyrinth *labyrinth) {
    for (int i = 0; i < labyrinth->rows; i++) {
        for (int j = 0; j < labyrinth->cols; j++) {
            putchar(labyrinth->map[i][j]);
        }
        putchar('\n');
    }
}
void printUsage() {
    printf("Usage:\n");
    printf("  labyrinth --map map.txt --player id\n");
    printf("  labyrinth -m map.txt -p id\n");
    printf("  labyrinth --map map.txt --player id --move direction\n");
    printf("  labyrinth --version\n");
}

bool isValidPlayer(char playerId) {
    // TODO: Implement this function
    if (playerId >= '0' && playerId <= '9') {
        return true;
    }
    return false;
}

bool loadMap(Labyrinth *labyrinth, const char *filename) {
    // TODO: Implement this function
    FILE *file = fopen(filename, "r");
    if (!file) {
        return false;
    }
    labyrinth->rows = 0;
    labyrinth->cols = 0;

    char line[MAX_COLS + 2]; // +2 for newline and null terminator
    while (fgets(line, sizeof(line), file)) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0'; // Remove newline character
            len--;
        }
        if (len > MAX_COLS) {
            fclose(file);
            return false; // Exceeded maximum columns
        }
        if(labyrinth->cols!=0&&len!=labyrinth->cols){
            fclose(file);
            return false; // Inconsistent column lengths
        }

        if (len > labyrinth->cols) {
            labyrinth->cols = len;
        }
        if (labyrinth->rows < MAX_ROWS) {
            strncpy(labyrinth->map[labyrinth->rows], line, MAX_COLS);
            labyrinth->rows++;
        } else {    
            fclose(file);
            return false; // Exceeded maximum rows
        }
    }
    fclose(file);
    return true;
}

Position findPlayer(Labyrinth *labyrinth, char playerId) {
    // TODO: Implement this function
    int row,col;
    row=labyrinth->rows;
    col=labyrinth->cols;
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            if(labyrinth->map[i][j]==playerId){
                Position pos = {i, j};
                return pos;
            }
        }
    }
    Position pos = {-1, -1};
    return pos;
}

Position findFirstEmptySpace(Labyrinth *labyrinth) {
    // TODO: Implement this function
    int row,col;
    row=labyrinth->rows;
    col=labyrinth->cols;
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            if(labyrinth->map[i][j]=='.'){
                Position pos = {i, j};
                return pos;
            }
        }
    }
    Position pos = {-1, -1};
    return pos;
}

bool isEmptySpace(Labyrinth *labyrinth, int row, int col) {
    // TODO: Implement this function
    int maxRow = labyrinth->rows;
    int maxCol = labyrinth->cols;
    if (row < 0 || row >= maxRow || col < 0 || col >= maxCol) {
        return false;
    }
    if (labyrinth->map[row][col] == '.') {
        return true;
    }
    return false;
}

bool movePlayer(Labyrinth *labyrinth, char playerId, const char *direction) {
    // TODO: Implement this function
    Position playerPos = findPlayer(labyrinth, playerId);
    if (playerPos.row == -1 || playerPos.col == -1) {
        playerPos=findFirstEmptySpace(labyrinth);
        if (playerPos.row == -1 || playerPos.col == -1) {
            return false;
        }
    }

    int newRow = playerPos.row;
    int newCol = playerPos.col;

    if (strcmp(direction, "up") == 0) {
        newRow--;
    } else if (strcmp(direction, "down") == 0) {
        newRow++;
    } else if (strcmp(direction, "left") == 0) {
        newCol--;
    } else if (strcmp(direction, "right") == 0) {
        newCol++;
    } else {
        return false;
    }

    if (isEmptySpace(labyrinth, newRow, newCol)) {
        labyrinth->map[playerPos.row][playerPos.col] = '.';
        labyrinth->map[newRow][newCol] = playerId;
        return true;
    }

    return false;
}

bool saveMap(Labyrinth *labyrinth, const char *filename) {
    // TODO: Implement this function
    FILE *file = fopen(filename, "w");
    if (!file) {
        return false;
    }

    for (int i = 0; i < labyrinth->rows; i++) {
        for (int j = 0; j < labyrinth->cols; j++) {
            fputc(labyrinth->map[i][j], file);
        }
        fputc('\n', file);
    }

    fclose(file);
    return true;
}

// Check if all empty spaces are connected using DFS
void dfs(Labyrinth *labyrinth, int row, int col, bool visited[MAX_ROWS][MAX_COLS]) {
    // TODO: Implement this function
    visited[row][col] = true;
    if(row > 0 && isEmptySpace(labyrinth, row - 1, col) && !visited[row - 1][col]) {
        dfs(labyrinth, row - 1, col, visited);
    }
    if(row < labyrinth->rows - 1 && isEmptySpace(labyrinth, row + 1, col) && !visited[row + 1][col]) {
        dfs(labyrinth, row + 1, col, visited);
    }
    if(col > 0 && isEmptySpace(labyrinth, row, col - 1) && !visited[row][col - 1]) {
        dfs(labyrinth, row, col - 1, visited);
    }
    if(col < labyrinth->cols - 1 && isEmptySpace(labyrinth, row, col + 1) && !visited[row][col + 1]) {
        dfs(labyrinth, row, col + 1, visited);
    }   


}

bool isConnected(Labyrinth *labyrinth) {
    // TODO: Implement this function
    Position firstEmpty = findFirstEmptySpace(labyrinth);
    if (firstEmpty.row == -1 || firstEmpty.col == -1) {
        return true;   // 没有空地，空集视为连通的
    }
    bool visited[MAX_ROWS][MAX_COLS] = {false};
    dfs(labyrinth, firstEmpty.row, firstEmpty.col, visited);
    for(int i = 0; i < labyrinth->rows; i++) {
        for(int j = 0; j < labyrinth->cols; j++) {
            if(isEmptySpace(labyrinth, i, j) && !visited[i][j]) {
                return false;
            }
        }
    }

    return true;
}
