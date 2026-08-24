#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <testkit.h>
#include "labyrinth.h"

int main(int argc, char *argv[]) {
    // TODO: Implement this function
    return 0;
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
    return false;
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
        return false;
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
