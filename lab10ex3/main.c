#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define ROWS 5
#define COLS 6

int grid[ROWS][COLS] = {
    {0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 0, 0},
    {0, 1, 0, 0, 1, 0},
    {0, 0, 0, 0, 1, 0}
};

typedef struct {
    int x, y;
    int f, g, h;
    int parentX, parentY;
} Node;

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

void aStar(int startX, int startY, int endX, int endY) {
    Node openList[100];
    int openCount = 0;
    int closedList[ROWS][COLS] = {0};

    openList[openCount++] = (Node){startX, startY, 0, 0, 0, -1, -1};

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (openCount > 0) {
        int minIdx = 0;
        for (int i = 1; i < openCount; i++) {
            if (openList[i].f < openList[minIdx].f) {
                minIdx = i;
            }
        }

        Node current = openList[minIdx];
        openList[minIdx] = openList[--openCount];
        closedList[current.x][current.y] = 1;

        if (current.x == endX && current.y == endY) {
            printf("Drum gasit cu costul: %d\n", current.g);
            return;
        }

        for (int i = 0; i < 4; i++) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];

            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && grid[nx][ny] == 0 && closedList[nx][ny] == 0) {
                int g = current.g + 1;
                int h = heuristic(nx, ny, endX, endY);
                int f = g + h;

                openList[openCount++] = (Node){nx, ny, f, g, h, current.x, current.y};
            }
        }
    }
    printf("Nu exista drum.\n");
}

int main() {
    aStar(0, 0, 4, 5);
    return 0;
}