#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_LENGTH (WIDTH * HEIGHT)

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

static Point snake[MAX_LENGTH];
static int snakeLength;
static Point food;
static Direction direction;
static Direction pendingDirection;
static int score;
static int gameOver;

static void setCursorVisible(int visible) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor;

    GetConsoleCursorInfo(console, &cursor);
    cursor.bVisible = visible ? TRUE : FALSE;
    SetConsoleCursorInfo(console, &cursor);
}

static void setCursorPosition(int x, int y) {
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD position = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(console, position);
}

static void resetGame(void) {
    int i;

    snakeLength = 4;
    score = 0;
    gameOver = 0;
    direction = DIR_RIGHT;
    pendingDirection = DIR_RIGHT;

    for (i = 0; i < snakeLength; ++i) {
        snake[i].x = WIDTH / 2 - i;
        snake[i].y = HEIGHT / 2;
    }

    food.x = WIDTH / 4;
    food.y = HEIGHT / 2;
}

static int isSamePoint(Point a, Point b) {
    return a.x == b.x && a.y == b.y;
}

static int isSnakePoint(Point point) {
    int i;

    for (i = 0; i < snakeLength; ++i) {
        if (isSamePoint(snake[i], point)) {
            return 1;
        }
    }
    return 0;
}

static void placeFood(void) {
    do {
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;
    } while (isSnakePoint(food));
}

static int isOpposite(Direction first, Direction second) {
    return (first == DIR_UP && second == DIR_DOWN) ||
           (first == DIR_DOWN && second == DIR_UP) ||
           (first == DIR_LEFT && second == DIR_RIGHT) ||
           (first == DIR_RIGHT && second == DIR_LEFT);
}

static void readInput(void) {
    if (!_kbhit()) {
        return;
    }

    int key = _getch();
    if (key == 224 || key == 0) {
        key = _getch();
    }

    Direction newDirection = pendingDirection;
    switch (key) {
        case 'w':
        case 'W':
        case 72:
            newDirection = DIR_UP;
            break;
        case 's':
        case 'S':
        case 80:
            newDirection = DIR_DOWN;
            break;
        case 'a':
        case 'A':
        case 75:
            newDirection = DIR_LEFT;
            break;
        case 'd':
        case 'D':
        case 77:
            newDirection = DIR_RIGHT;
            break;
        case 'q':
        case 'Q':
            exit(0);
        default:
            break;
    }

    if (!isOpposite(direction, newDirection)) {
        pendingDirection = newDirection;
    }
}

static void update(void) {
    int i;
    Point next;

    direction = pendingDirection;
    next = snake[0];

    if (direction == DIR_UP) --next.y;
    if (direction == DIR_DOWN) ++next.y;
    if (direction == DIR_LEFT) --next.x;
    if (direction == DIR_RIGHT) ++next.x;

    if (next.x < 0 || next.x >= WIDTH || next.y < 0 || next.y >= HEIGHT) {
        gameOver = 1;
        return;
    }

    for (i = 1; i < snakeLength; ++i) {
        if (isSamePoint(next, snake[i])) {
            gameOver = 1;
            return;
        }
    }

    if (isSamePoint(next, food)) {
        ++snakeLength;
        ++score;
        placeFood();
    }

    for (i = snakeLength - 1; i > 0; --i) {
        snake[i] = snake[i - 1];
    }
    snake[0] = next;
}

static void draw(void) {
    int x;
    int y;
    int i;

    setCursorPosition(0, 0);
    printf("Greedy Snake | Score: %d | Controls: WASD / Arrow Keys | Q: Quit\n", score);
    printf("+");
    for (x = 0; x < WIDTH; ++x) putchar('-');
    printf("+\n");

    for (y = 0; y < HEIGHT; ++y) {
        putchar('|');
        for (x = 0; x < WIDTH; ++x) {
            Point point = {x, y};
            char symbol = ' ';

            if (isSamePoint(point, snake[0])) {
                symbol = '@';
            } else {
                for (i = 1; i < snakeLength; ++i) {
                    if (isSamePoint(point, snake[i])) {
                        symbol = 'o';
                        break;
                    }
                }
            }
            if (isSamePoint(point, food)) {
                symbol = '*';
            }
            putchar(symbol);
        }
        printf("|\n");
    }

    printf("+");
    for (x = 0; x < WIDTH; ++x) putchar('-');
    printf("+\n");

    if (gameOver) {
        printf("\nGame Over! Score: %d\nPress R to restart or Q to quit.\n", score);
    }
}

int main(void) {
    srand((unsigned int)GetTickCount64());
    setCursorVisible(0);
    resetGame();

    while (1) {
        draw();
        readInput();

        if (gameOver) {
            int key = _getch();
            if (key == 'r' || key == 'R') {
                resetGame();
                continue;
            }
            if (key == 'q' || key == 'Q') {
                break;
            }
            continue;
        }

        update();
        Sleep(100);
    }

    setCursorVisible(1);
    system("cls");
    return 0;
}