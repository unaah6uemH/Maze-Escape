#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 9
#define COLS 15
#define MAX_HEALTH 3
#define STAGE_COUNT 3
#define RECORD_FILE "maze_record.txt"

typedef struct {
    int row;
    int col;
    int hasKey;
    int health;
    int moveCount;
    int score;
} Player;

typedef struct {
    char map[ROWS][COLS + 1];
    int startRow;
    int startCol;
} Stage;

const Stage stages[STAGE_COUNT] = {
    {
        {
            "###############",
            "#.....#......E#",
            "#.###########.#",
            "#.###########.#",
            "#.###########.#",
            "#.###########.#",
            "#.###########.#",
            "#K...........T#",
            "###############"
        },
        1, 1
    },
    {
        {
            "###############",
            "#.....#......E#",
            "#.###...#####.#",
            "#...#.....###.#",
            "#.#.#.###...#.#",
            "#...#.....#...#",
            "#.###.###.###.#",
            "#K...........T#",
            "###############"
        },
        1, 1
    },
    {
        {
            "###############",
            "#.....#......E#",
            "#.##...##....#.#",
            "#...#.#...##..#",
            "#.#...#.#...#.#",
            "#...#...#.....#",
            "#.###...##....#",
            "#K...........T#",
            "###############"
        },
        1, 1
    }
};

void showTitle(void);
void showInstructions(void);
void showMaze(const char map[ROWS][COLS + 1], const Player *player, int stageNumber);
int movePlayer(char map[ROWS][COLS + 1], Player *player, char command);
int playStage(int stageIndex, Player *player);
int playGame(void);
int readRecord(void);
void saveRecord(int score);
void waitForEnter(void);
int getMenuChoice(void);

int main(void) {
    int choice;

    while (1) {
        showTitle();
        
        printf("1. Game Start\n");
        printf("2. Game Rule\n");
        printf("3. Best Record\n");
        printf("4. Exit\n");
        printf(": ");

        choice = getMenuChoice();

        switch (choice) {
        case 1:
            playGame();
            break;
        case 2:
            showInstructions();
            waitForEnter();
            break;
        case 3:
            printf("\nBest Record: %d\n", readRecord());
            waitForEnter();
            break;
        case 4:
            printf("\nEnd game.\n");
            return 0;
        default:
            printf("\nEnter the correct number.\n");
            waitForEnter();
        }
    }
}

void showTitle(void) {
    printf("\n=================================\n");
    printf("          MAZE ESCAPE\n");
    printf("=================================\n");
}

void showInstructions(void) {
    printf("\n[Game Rule]\n");
    printf("- W: move up\n");
    printf("- A: move left\n");
    printf("- S: move down\n");
    printf("- D: move right\n");
    printf("- Q: give up\n\n");
    printf("- K: key, E: exit, T: trap\n\n");
    printf("- You need to get the key and reach the exit to move on to the next stage.\n");
    printf("- If you hit a trap, your health goes down by 1, and the game ends if your health hits 0.\n");
    printf("- Every time you move, your move count goes up, and your score is calculated based on your remaining health and number of moves.\n");
}

void showMaze(const char map[ROWS][COLS + 1], const Player *player, int stageNumber) {
    int row;
    int col;

    printf("\n[STAGE %d]  HEALTH: %d  KEY: %s  MOVED: %d  SCORE: %d\n\n", stageNumber, player->health, player->hasKey ? "collected" : "not collected", player->moveCount, player->score);

    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (row == player->row && col == player->col)
                printf("P");
            else
                printf("%c", map[row][col]);
        }
        printf("\n");
    }
}

int movePlayer(char map[ROWS][COLS + 1], Player *player, char command) {
    int nextRow = player->row;
    int nextCol = player->col;
    char target;

    switch (command) {
    case 'w':
    case 'W':
        nextRow--;
        break;
    case 'a':
    case 'A':
        nextCol--;
        break;
    case 's':
    case 'S':
        nextRow++;
        break;
    case 'd':
    case 'D':
        nextCol++;
        break;
    default:
        printf("\nEnter one of W, A, S, D.\n");
        return 0;
    }

    target = map[nextRow][nextCol];

    if (target == '#') {
        printf("\nCan't move, you're blocked by the wall.\n");
        return 0;
    }

    if (target == 'E' && !player->hasKey) {
        printf("\nCan't get through the exit because you don't have the key.\n");
        return 0;
    }

    player->row = nextRow;
    player->col = nextCol;
    player->moveCount++;

    if (target == 'K') {
        player->hasKey = 1;
        map[nextRow][nextCol] = '.';
        printf("\nKey collected!\n");
    } else if (target == 'T') {
        player->health--;
        map[nextRow][nextCol] = '.';
        printf("\nCaught in a trap. Health decreased by 1.\n");
    }

    return 1;
}

int playStage(int stageIndex, Player *player) {
    char map[ROWS][COLS + 1];
    char input[100];
    char command;
    int row;

    for (row = 0; row < ROWS; row++) {
        strcpy(map[row], stages[stageIndex].map[row]);
    }

    player->row = stages[stageIndex].startRow;
    player->col = stages[stageIndex].startCol;
    player->hasKey = 0;

    while (player->health > 0) {
        showMaze((const char (*)[COLS + 1])map, player, stageIndex + 1);

        if (map[player->row][player->col] == 'E' && player->hasKey) {
            printf("\nSTAGE %d ClEAR!\n", stageIndex + 1);
            player->score += 100 + player->health * 20;
            return 1;
        }

        printf("\nW/A/S/D: Move, Q: Give Up: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 0;
        }

        command = input[0];

        if (command == 'q' || command == 'Q') {
            printf("\nGame gived up.\n");
            return 0;
        }

        if (movePlayer(map, player, command) && player->health <= 0) {
            printf("\nCompletely out of energy.\n");
            return 0;
        }
    }

    return 0;
}

int playGame(void) {
    Player player = { 0, 0, 0, MAX_HEALTH, 0, 0 };
    int stage;

    printf("\nGame start!\n");

    for (stage = 0; stage < STAGE_COUNT; stage++) {
        if (!playStage(stage, &player)) {
            printf("\nGAME OVER!\n");
            printf("TOTAL SCROE: %d\n", player.score);
            waitForEnter();
            return 0;
        }
    }

    printf("\n=================================\n");
    printf("       You escaped every maze!\n");
    printf("       TOTAL SCORE: %d\n", player.score);
    printf("=================================\n");

    if (player.score > readRecord()) {
        saveRecord(player.score);
        printf("NEW RECORD!\n");
    }

    waitForEnter();
    return 1;
}

int readRecord(void) {
    FILE *file;
    int record = 0;

    file = fopen(RECORD_FILE, "r");

    if (file == NULL) {
        return 0;
    }

    fscanf(file, "%d", &record);
    fclose(file);

    return record;
}

void saveRecord(int score) {
    FILE *file;

    file = fopen(RECORD_FILE, "w");

    if (file == NULL) {
        printf("Can't save the log file.\n");
        return;
    }

    fprintf(file, "%d\n", score);
    fclose(file);
}

void waitForEnter(void) {
    char input[100];

    printf("\nPress enter to return to the menu");
    fgets(input, sizeof(input), stdin);
}

int getMenuChoice(void) {
    char input[100];
    int choice;

    if (fgets(input, sizeof(input), stdin) == NULL) {
        return 4;
    }

    if (sscanf(input, "%d", &choice) != 1) {
        return 0;
    }

    return choice;
}
