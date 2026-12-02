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
        printf("1. 게임 시작\n");
        printf("2. 게임 방법\n");
        printf("3. 최고 기록\n");
        printf("4. 종료\n");
        printf("선택: ");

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
            printf("\n현재 최고 기록: %d점\n", readRecord());
            waitForEnter();
            break;
        case 4:
            printf("\n게임을 종료합니다.\n");
            return 0;
        default:
            printf("\n올바른 번호를 입력하세요.\n");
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
    printf("\n[게임 방법]\n");
    printf("- W: 위로 이동\n");
    printf("- A: 왼쪽으로 이동\n");
    printf("- S: 아래로 이동\n");
    printf("- D: 오른쪽으로 이동\n");
    printf("- Q: 현재 게임 포기\n");
    printf("- K: 열쇠, E: 출구, T: 함정\n");
    printf("- 열쇠를 획득한 뒤 출구에 도착해야 다음 단계로 이동합니다.\n");
    printf("- 함정에 닿으면 체력이 1 감소하며, 체력이 0이 되면 게임이 종료됩니다.\n");
    printf("- 이동할 때마다 이동 횟수가 증가하고, 남은 체력과 이동 횟수에 따라 점수가 계산됩니다.\n");
}

void showMaze(const char map[ROWS][COLS + 1], const Player *player, int stageNumber) {
    int row;
    int col;

    printf("\n[STAGE %d]  체력: %d  열쇠: %s  이동: %d  점수: %d\n",
        stageNumber, player->health,
        player->hasKey ? "획득" : "없음",
        player->moveCount, player->score);

    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (row == player->row && col == player->col) {
                printf("P");
            } else {
                printf("%c", map[row][col]);
            }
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
        printf("W, A, S, D 중 하나를 입력하세요.\n");
        return 0;
    }

    target = map[nextRow][nextCol];

    if (target == '#') {
        printf("벽에 막혀 이동할 수 없습니다.\n");
        return 0;
    }

    if (target == 'E' && !player->hasKey) {
        printf("열쇠가 없어 출구를 통과할 수 없습니다.\n");
        return 0;
    }

    player->row = nextRow;
    player->col = nextCol;
    player->moveCount++;

    if (target == 'K') {
        player->hasKey = 1;
        map[nextRow][nextCol] = '.';
        printf("열쇠를 획득했습니다!\n");
    } else if (target == 'T') {
        player->health--;
        map[nextRow][nextCol] = '.';
        printf("함정에 걸렸습니다. 체력이 1 감소했습니다.\n");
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
            printf("\nSTAGE %d 클리어!\n", stageIndex + 1);
            player->score += 100 + player->health * 20;
            return 1;
        }

        printf("이동 입력 (W/A/S/D, Q: 포기): ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 0;
        }

        command = input[0];

        if (command == 'q' || command == 'Q') {
            printf("게임을 포기했습니다.\n");
            return 0;
        }

        if (movePlayer(map, player, command) && player->health <= 0) {
            printf("\n체력이 모두 소진되었습니다.\n");
            return 0;
        }
    }

    return 0;
}

int playGame(void) {
    Player player = { 0, 0, 0, MAX_HEALTH, 0, 0 };
    int stage;

    printf("\n게임을 시작합니다!\n");

    for (stage = 0; stage < STAGE_COUNT; stage++) {
        if (!playStage(stage, &player)) {
            printf("\n게임 오버!\n");
            printf("최종 점수: %d점\n", player.score);
            waitForEnter();
            return 0;
        }
    }

    printf("\n=================================\n");
    printf("       모든 미로를 탈출했습니다!\n");
    printf("       최종 점수: %d점\n", player.score);
    printf("=================================\n");

    if (player.score > readRecord()) {
        saveRecord(player.score);
        printf("새로운 최고 기록을 달성했습니다!\n");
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
        printf("기록 파일을 저장할 수 없습니다.\n");
        return;
    }

    fprintf(file, "%d\n", score);
    fclose(file);
}

void waitForEnter(void) {
    char input[100];

    printf("\nEnter 키를 누르면 메뉴로 돌아갑니다.");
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
