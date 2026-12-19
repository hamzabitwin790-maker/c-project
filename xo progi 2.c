#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char board[9];

static const int wins[8][3] = {
    {0,1,2}, {3,4,5}, {6,7,8},
    {0,3,6}, {1,4,7}, {2,5,8},
    {0,4,8}, {2,4,6}
};

void flush_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void init_board(void) {
    int i;
    for (i = 0; i < 9; i++)
        board[i] = '1' + i;
}

void print_board(void) {
    int i;
    printf("\n");
    for (i = 0; i < 9; i += 3) {
        printf(" %c | %c | %c \n", board[i], board[i + 1], board[i + 2]);
        if (i < 6) printf("---+---+---\n");
    }
    printf("\n");
}

int is_free(int i) {
    return board[i] != 'X' && board[i] != 'O';
}

/* 'X' or 'O' = winner, 'D' = draw, ' ' = game continues */
char check_winner(void) {
    int i;
    for (i = 0; i < 8; i++) {
        if (board[wins[i][0]] == board[wins[i][1]] &&
            board[wins[i][1]] == board[wins[i][2]])
            return board[wins[i][0]];
    }
    for (i = 0; i < 9; i++)
        if (is_free(i))
            return ' ';
    return 'D';
}

/* Bot is 'O' (maximizes), human is 'X' (minimizes) */
int minimax(char player, int depth) {
    char w = check_winner();
    int i, score, best;
    char saved;

    if (w == 'O') return 10 - depth;
    if (w == 'X') return depth - 10;
    if (w == 'D') return 0;

    best = (player == 'O') ? -100 : 100;
    for (i = 0; i < 9; i++) {
        if (!is_free(i)) continue;
        saved = board[i];
        board[i] = player;
        score = minimax(player == 'O' ? 'X' : 'O', depth + 1);
        board[i] = saved;
        if (player == 'O') {
            if (score > best) best = score;
        } else {
            if (score < best) best = score;
        }
    }
    return best;
}

/* level 1 = easy (random), level 2 = hard (minimax) */
int bot_move(int level) {
    int moves[9], count = 0, i, score, best = -100;
    char saved;

    if (level == 1) {
        for (i = 0; i < 9; i++)
            if (is_free(i)) moves[count++] = i;
        return moves[rand() % count];
    }

    for (i = 0; i < 9; i++) {
        if (!is_free(i)) continue;
        saved = board[i];
        board[i] = 'O';
        score = minimax('X', 1);
        board[i] = saved;
        if (score > best) {
            best = score;
            count = 0;
            moves[count++] = i;
        } else if (score == best) {
            moves[count++] = i;
        }
    }
    return moves[rand() % count];
}

int ask_number(const char *text, int min, int max) {
    int n, r;
    while (1) {
        printf("%s", text);
        r = scanf("%d", &n);
        if (r == EOF)
            exit(0);
        if (r == 1 && n >= min && n <= max)
            return n;
        flush_input();
        printf("Invalid input, try again.\n");
    }
}

int main(void) {
    int mode, level = 0, choice;
    char player, result, again = 'y';

    srand((unsigned)time(NULL));

    printf("=== Tic Tac Toe (X O) ===\n");
    mode = ask_number("1) Play vs Bot\n2) Two players\nChoose: ", 1, 2);
    if (mode == 1)
        level = ask_number("Bot level: 1) Easy  2) Hard : ", 1, 2);

    while (again == 'y' || again == 'Y') {
        init_board();
        player = 'X';
        result = ' ';

        while (result == ' ') {
            print_board();

            if (mode == 1 && player == 'O') {
                choice = bot_move(level) + 1;
                printf("Bot plays: %d\n", choice);
            } else {
                printf("Player %c", player);
                choice = ask_number(" - choose a cell (1-9): ", 1, 9);
                if (!is_free(choice - 1)) {
                    printf("Cell already taken, try again.\n");
                    continue;
                }
            }

            board[choice - 1] = player;
            result = check_winner();
            player = (player == 'X') ? 'O' : 'X';
        }

        print_board();
        if (result == 'D')
            printf("Draw!\n");
        else if (mode == 1)
            printf(result == 'X' ? "You win!\n" : "Bot wins!\n");
        else
            printf("Player %c wins!\n", result);

        printf("Play again? (y/n): ");
        if (scanf(" %c", &again) != 1)
            break;
    }

    printf("Press Enter to exit...");
    flush_input();
    getchar();
    return 0;
}
