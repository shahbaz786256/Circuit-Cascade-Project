// ============================================================================
//  Name:        Shahbaz Khuram Abdullah Sadiq
//  Roll number: 26F-0715       26F-0711
//  Phase:       2 (everything inside main: no functions, no files)
//  Program:     Circuit Cascade, a puzzle game on an 8 by 8 board of wire tiles
// ============================================================================

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
using namespace std;

// ============================================================================
//  CIRCUIT CASCADE  -  STARTER DATA (constants and tables only, no logic)
//  Paste this above main(). Do not change the values.
// ============================================================================

// ---------- Board ----------
const int ROWS = 8;
const int COLS = 8;
const int CELLS = ROWS * COLS; // 64

// ---------- Tile types ----------
const int STRAIGHT = 0;
const int CORNER = 1;
const int TEE = 2; // T-junction
const int CROSS = 3;
const int SOURCE = 4;  // fixed
const int BATTERY = 5; // fixed
const int TILE_TYPES = 6;
const char TILE_CODE[TILE_TYPES] = {'I', 'L', 'T', 'X', 'S', 'B'};

// ---------- Directions ----------
const int DIRS = 4;
const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
const int ROW_STEP[DIRS] = {-1, 0, 1, 0};
const int COL_STEP[DIRS] = {0, 1, 0, -1};
const char DIR_LETTER[DIRS] = {'U', 'R', 'D', 'L'};

// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
// A tile with rotation rot is open toward dir when BASE_OPEN[type][(dir - rot + 4) % 4] is true.
const bool BASE_OPEN[TILE_TYPES][DIRS] = {
    {true, false, true, false}, // STRAIGHT (rotation 0 = vertical)
    {true, true, false, false}, // CORNER   (rotation 0 = up and right)
    {true, true, true, false},  // TEE      (rotation 0 = closed on the left)
    {true, true, true, true},   // CROSS
    {true, true, true, true},   // SOURCE
    {true, true, true, true}    // BATTERY
};

// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
const int GEN_WEIGHT[4] = {30, 35, 25, 10};

// ---------- Rules ----------
const int MAX_STAGES = 10;    // at most 10 cascade stages after one move
const int MAX_MULTIPLIER = 3; // stage multiplier: 1, 2, then 3 at most
const int POINTS_PER_TILE = 10;
const int POINTS_BATTERY = 100;
const int BONUS_PER_MOVE = 10; // victory bonus for each move left
const int START_TRIES = 500;   // attempts to build a start board with no circuit

// ---------- Levels ----------
const int LEVELS = 3;
const char LEVEL_NAME[LEVELS][20] = {"First Spark", "Twin Cells", "Power Grid"};
const int LEVEL_MOVES[LEVELS] = {25, 22, 20};
const int LEVEL_TARGET[LEVELS] = {400, 1000, 1800};
const int LEVEL_HINTS[LEVELS] = {3, 3, 2};
// '?' = random tile, 'S' = source, 'B' = battery
const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
    {"????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????"},
    {"???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B"},
    {"B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????"}};

// ---------- High scores ----------
const int MAX_SCORES = 5;
const int NAME_SIZE = 21; // 20 characters + '\0'

// ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;

// ---------- Test boards (for testing only) ----------
// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
// instead of random tiles. Set it back to 0 before you submit.
// Each cell is 2 characters: the tile code, then its rotation (0 to 3).
const int DEV_TEST = 0;
const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
    {// V1
     "I0I2I2L1T0T1L3X2",
     "T3L2I0L3L3L1T1L1",
     "I1L1I2T1L3X2T2L3",
     "S0I1I1I0I1I1I1B0",
     "L1L1T2X3L2X3L1L2",
     "T0L0I0I0L1T0X1L1",
     "I0L0I2L1L0I0I0I0",
     "L2I1X1T0L0L1I0L0"},
    {// V2
     "I0I2I2L1T0T1L3X2",
     "T3L2I0L3L3L1T1L1",
     "I1L1I2I1L3X2T2L3",
     "S0I1I1I0I1I1I1B0",
     "L1L1T2X3L2X3L1L2",
     "T0L0I0I0L1T0X1L1",
     "I0L0I2L1L0I0I0I0",
     "L2I1X1T0L0L1I0L0"},
    {// V3
     "L3T3L3L3I1L3B0L1",
     "I3X3T1X3L1I2I0X3",
     "I3X3L0I1L3I1I0L3",
     "S0I1I1I0I1I1T2T3",
     "I3T1T3L0L1T2I0X1",
     "I1L0T3L2T0I1I0I0",
     "I1L2L1T0I2I3I0X1",
     "T1T1I0T3L2I0B0L1"},
    {// V4
     "T0L3T0I3L2T1I3B0",
     "L2I3I2L3L2L1T2T2",
     "I3X1L3I0L1I2T2X1",
     "L3L3I2L1I3L0I3L0",
     "S0I1L1T1I0L1I2L3",
     "L1T2I0I2L2I1X1L2",
     "L3I1L3L2L0L3L1L3",
     "T1X2T3T3I1L3L1L2"}};

// ---------- Colours (bonus B2) ----------
const int CLR_RESET = 0, CLR_YELLOW = 1, CLR_RED = 2, CLR_GREY = 3;
const int CLR_WHITE = 4, CLR_PURPLE = 5, CLR_BLUE = 6, CLR_GREEN = 7;
const int CLR_CYAN = 8;

const char COLOUR_CODE[9][12] = {
    "\033[0m",
    "\033[1;93m",
    "\033[1;91m",
    "\033[90m",
    "\033[1;97m",
    "\033[1;95m",
    "\033[1;94m",
    "\033[1;92m",
    "\033[1;96m"};

int main()
{
    const int BANNER_WIDTH = 62;
    const int PERCENT = 100;
    system("");
    srand((unsigned)time(0));
    cout << setfill('=');
    cout << left << setw(BANNER_WIDTH) << "" << endl;
    cout << setfill(' ');
    cout << "\033[1;93m  C I R C U I T   C A S C A D E \033[0m" << endl;
    cout << "  Connect the source to the batteries. Trigger cascades." << endl;
    cout << setfill('=');
    cout << left << setw(BANNER_WIDTH) << "" << endl;
    cout << setfill(' ');

    // ===== VARIABLES: player and input =====
    char name[NAME_SIZE];
    char line[LINE_SIZE];
    int letter = 0;
    int len = 0;
    bool correct = false;

    // ===== NAME INPUT (D1) =====
    do
    {
        cout << "Enter your name: ";
        // DUPLICATE 1 of 5: read one line (name)
        if (!cin.getline(line, LINE_SIZE))
            return 0;

        // DUPLICATE 1 of 4: trim spaces at both ends
        int start = 0;
        while (line[start] == ' ')
        {
            start++;
        }

        int end = (int)strlen(line) - 1;
        while (end >= start && line[end] == ' ')
        {
            end--;
        }

        int k = 0;
        for (int i = start; i <= end; i++)
        {
            line[k] = line[i];
            k++;
        }
        line[k] = '\0';
        letter = 0;
        correct = true;
        len = k;

        for (int i = 0; i < len; i++)
        {
            if ((line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= 'a' && line[i] <= 'z'))
            {
                letter += 1;
            }
            if (!((line[i] >= 'A' && line[i] <= 'Z') || (line[i] >= 'a' && line[i] <= 'z') || (line[i] >= '0' && line[i] <= '9') || line[i] == ' '))
            {
                correct = false;
            }
        }
        if (letter < 1 || len < 1 || len > NAME_SIZE - 1 || !correct)
        {
            cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
        }

    } while (letter < 1 || len < 1 || len > NAME_SIZE - 1 || !correct);

    strcpy(name, line);
    cout << "Welcome, " << name << "!" << endl;

    // ===== VARIABLES: high scores and level state =====
    char high_score_name[MAX_SCORES][NAME_SIZE] = {0};
    int high_score_value[MAX_SCORES] = {0};
    int high_score_level[MAX_SCORES] = {0};
    int high_score_count = 0;
    int type[ROWS][COLS];
    int rot[ROWS][COLS];
    int current_level_index = 0;
    int moves_left = 0;
    int hints_left = 0;
    int score = 0;
    bool powered[ROWS][COLS];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    bool show_help = false; // print the command list on the next screen
    int best_stage = 0;     // highest stage reached in one move (for the summary)
    int cascade_count = 0;  // moves that gave 2 or more stages
    bool level_running = false;
    char message[LINE_SIZE] = "";

    // ===== VARIABLES: network search (D5) =====
    int queue[CELLS];
    int head = 0;
    int tail = 0;
    int powered_tiles = 0;
    int powered_batteries = 0; // powered batteries

    while (true)
    {
        // ===== MAIN MENU (D1) =====
        cout << "\nMAIN MENU\n"
                "  1  Play a level\n"
                "  2  How to play\n"
                "  3  High scores\n"
                "  0  Exit\n";

        int main_choice = -1;
        bool valid;

        // DUPLICATE 1 of 2: menu number reading
        do
        {
            valid = true;
            cout << "Choice: ";
            // DUPLICATE 2 of 5: read one line (main menu)
            if (!cin.getline(line, LINE_SIZE))
                return 0;

            // DUPLICATE 2 of 4: trim spaces at both ends (position only)
            int first = 0;
            while (line[first] == ' ')
                first++;
            int last_char = (int)strlen(line) - 1;
            while (last_char >= first && line[last_char] == ' ')
                last_char--;

            int length = last_char - first + 1;
            if (length < 1)
                valid = false;
            else
            {
                main_choice = 0;
                for (int i = first; i <= last_char; i++)
                {
                    if (line[i] < '0' || line[i] > '9')
                    {
                        valid = false;
                        break;
                    }
                    main_choice = main_choice * 10 + (line[i] - '0');
                }
            }

            if (!valid)
                cout << "Please type a number.\n";
            else if (main_choice < 0 || main_choice > 3)
            {
                cout << "Please choose a number from 0 to 3.\n";
                valid = false;
            }
        } while (!valid);

        if (main_choice == 0)
        {
            break;
        }
        else if (main_choice == 2)
        {
            // ===== HOW TO PLAY (F3) =====
            cout << "\n--- HOW TO PLAY ---\n"
                    "Connect the source (S) to a battery (B) on the 8x8 board by rotating\n"
                    "and swapping wire tiles. Two neighbouring tiles connect only when\n"
                    "both have an arm on the side they share.\n\n"
                    "When energy reaches a battery, you complete a circuit:\n"
                    "  - Points = powered wire tiles x 10 x multiplier + 100 per battery.\n"
                    "  - Powered wire tiles are replaced by new random tiles.\n"
                    "  - If new tiles form another circuit, you get a CASCADE (multiplier x2, then x3 max).\n"
                    "  - Reach the target score before moves run out (+10 bonus per move left).\n\n"
                    "COMMANDS:\n"
                    "  R row col          - Rotate tile clockwise (1 move)\n"
                    "  S row col U/D/L/R  - Swap tile with neighbour (1 move)\n"
                    "  H                  - Show a hint (free, limited per level)\n"
                    "  HELP               - Show command list (free)\n"
                    "  Q                  - Quit level (free, score not saved)\n"
                    "-------------------\n";
        }
        else if (main_choice == 3)
        {
            // ===== HIGH SCORES (D7) =====
            if (high_score_count == 0)
            {
                cout << "\nNo levels completed yet.\n";
            }
            else
            {
                cout << "\nHIGH SCORES\n";
                cout << left << setw(6) << "Rank" << setw(22) << "Name"
                     << setw(8) << "Score" << "Level\n";
                for (int i = 0; i < high_score_count; i++)
                {
                    cout << left << setw(6) << (i + 1) << setw(22) << high_score_name[i]
                         << setw(8) << high_score_value[i] << high_score_level[i] << "\n";
                }
            }
        }
        else if (main_choice == 1)
        {
            // ===== LEVEL MENU (D1) =====
            cout << "\nCHOOSE A LEVEL\n";
            for (int i = 0; i < LEVELS; i++)
            {
                cout << "  " << (i + 1) << "  " << left << setw(13) << LEVEL_NAME[i]
                     << " moves " << setw(3) << LEVEL_MOVES[i]
                     << " target " << right << setw(4) << LEVEL_TARGET[i]
                     << "   hints " << LEVEL_HINTS[i] << "\n";
            }
            cout << "  0  Back\n";
            int level_choice = -1;
            bool level_valid;

            // DUPLICATE 2 of 2: menu number reading
            do
            {
                level_valid = true;
                cout << "Choice: ";
                // DUPLICATE 3 of 5: read one line (level menu)
                if (!cin.getline(line, LINE_SIZE))
                    return 0;

                // DUPLICATE 3 of 4: trim spaces at both ends (position only)
                int first = 0;
                while (line[first] == ' ')
                    first++;
                int last_char = (int)strlen(line) - 1;
                while (last_char >= first && line[last_char] == ' ')
                    last_char--;

                int length = last_char - first + 1;
                if (length < 1)
                    level_valid = false;
                else
                {
                    level_choice = 0;
                    for (int i = first; i <= last_char; i++)
                    {
                        if (line[i] < '0' || line[i] > '9')
                        {
                            level_valid = false;
                            break;
                        }
                        level_choice = level_choice * 10 + (line[i] - '0');
                    }
                }

                if (!level_valid)
                    cout << "Please type a number.\n";
                else if (level_choice < 0 || level_choice > LEVELS)
                {
                    cout << "Please choose a number from 0 to " << LEVELS << ".\n";
                    level_valid = false;
                }
            } while (!level_valid);

            if (level_choice == 0)
            {
                continue;
            }

            // ===== START A LEVEL (D2) =====
            current_level_index = level_choice - 1;
            moves_left = LEVEL_MOVES[current_level_index];
            hints_left = LEVEL_HINTS[current_level_index];
            score = 0;
            best_stage = 0;
            cascade_count = 0;
            show_help = false;
            strcpy(message, "Level started. Type a command.");

            // build the board; repeat while a battery is powered at the start
            for (int tries = 0; tries < START_TRIES; tries++)
            {
                for (int i = 0; i < ROWS; i++)
                {
                    for (int j = 0; j < COLS; j++)
                    {
                        char ch = LEVEL_LAYOUT[current_level_index][i][j];
                        if (ch == 'S')
                        {
                            type[i][j] = SOURCE;
                            rot[i][j] = 0;
                        }
                        else if (ch == 'B')
                        {
                            type[i][j] = BATTERY;
                            rot[i][j] = 0;
                        }
                        else
                        {
                            // DUPLICATE 1 of 2: random tile (start board)
                            int pick = rand() % PERCENT;
                            if (pick < GEN_WEIGHT[0])
                                type[i][j] = STRAIGHT;
                            else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1])
                                type[i][j] = CORNER;
                            else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
                                type[i][j] = TEE;
                            else
                                type[i][j] = CROSS;
                            rot[i][j] = rand() % DIRS;
                        }
                        if (DEV_TEST >= 1)
                        {
                            // testing only: use the fixed test board instead
                            int board_index = (DEV_TEST > 0) ? DEV_TEST - 1 : 0;
                            char code = TEST_BOARD[board_index][i][2 * j];
                            char digit = TEST_BOARD[board_index][i][2 * j + 1];

                            for (int t = 0; t < TILE_TYPES; t++)
                            {
                                if (TILE_CODE[t] == code)
                                    type[i][j] = t;
                            }
                            rot[i][j] = digit - '0';
                        }
                    }
                }

                // ===== NETWORK SEARCH (D5) =====
                // DUPLICATE 1 of 4: network search (start-board check)
                for (int r = 0; r < ROWS; r++)
                {

                    for (int c = 0; c < COLS; c++)
                    {
                        powered[r][c] = false;
                    }
                }
                head = 0;
                tail = 0;
                powered_tiles = 0;
                powered_batteries = 0;

                for (int r = 0; r < ROWS; r++)
                    for (int c = 0; c < COLS; c++)
                        if (type[r][c] == SOURCE)
                        {
                            powered[r][c] = true;
                            queue[tail] = r * COLS + c;
                            tail++;
                        }

                while (head < tail)
                {
                    int cur = queue[head];
                    head++;
                    int cr = cur / COLS;
                    int cc = cur % COLS;

                    for (int d = 0; d < DIRS; d++)
                    {
                        int nr = cr + ROW_STEP[d];
                        int nc = cc + COL_STEP[d];

                        if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
                            continue;
                        if (powered[nr][nc])
                            continue;

                        bool open_here = BASE_OPEN[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
                        int back = (d + 2) % 4;
                        bool open_there = BASE_OPEN[type[nr][nc]][(back - rot[nr][nc] + 4) % 4];

                        if (open_here && open_there)
                        {
                            powered[nr][nc] = true;
                            queue[tail] = nr * COLS + nc;
                            tail++;
                        }
                    }
                }

                for (int r = 0; r < ROWS; r++)
                    for (int c = 0; c < COLS; c++)
                        if (powered[r][c])
                        {
                            if (type[r][c] == BATTERY)
                                powered_batteries++;
                            else if (type[r][c] != SOURCE)
                                powered_tiles++;
                        }

                if (powered_batteries == 0)
                    break; // good start board: no battery is powered
            }

            // ===== LEVEL LOOP =====
            level_running = true;
            while (level_running)
            {
                // ===== NETWORK SEARCH (D5) =====
                // DUPLICATE 2 of 4: network search (level loop: screen and hint)
                for (int r = 0; r < ROWS; r++)
                    for (int c = 0; c < COLS; c++)
                        powered[r][c] = false;
                head = 0;
                tail = 0;
                powered_tiles = 0;
                powered_batteries = 0;

                for (int r = 0; r < ROWS; r++)
                    for (int c = 0; c < COLS; c++)
                        if (type[r][c] == SOURCE)
                        {
                            powered[r][c] = true;
                            queue[tail] = r * COLS + c;
                            tail++;
                        }

                while (head < tail)
                {
                    int cur = queue[head];
                    head++;
                    int cr = cur / COLS;
                    int cc = cur % COLS;

                    for (int d = 0; d < DIRS; d++)
                    {
                        int nr = cr + ROW_STEP[d];
                        int nc = cc + COL_STEP[d];

                        if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
                            continue;
                        if (powered[nr][nc])
                            continue;

                        bool open_here = BASE_OPEN[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
                        int back = (d + 2) % 4;
                        bool open_there = BASE_OPEN[type[nr][nc]][(back - rot[nr][nc] + 4) % 4];

                        if (open_here && open_there)
                        {
                            powered[nr][nc] = true;
                            queue[tail] = nr * COLS + nc;
                            tail++;
                        }
                    }
                }

                for (int r = 0; r < ROWS; r++)
                    for (int c = 0; c < COLS; c++)
                        if (powered[r][c])
                        {
                            if (type[r][c] == BATTERY)
                                powered_batteries++;
                            else if (type[r][c] != SOURCE)
                                powered_tiles++;
                        }

                // ===== SHOW SCREEN (D3): header =====
                cout << setfill('=');
                cout << left << setw(BANNER_WIDTH) << "" << endl;
                cout << setfill(' ');
                cout << "Level " << current_level_index + 1 << ": " << LEVEL_NAME[current_level_index]
                     << "         Player: " << name << "\n";
                cout << "Moves left: " << moves_left << "/" << LEVEL_MOVES[current_level_index]
                     << "       Score: \033[1;93m" << score << "/" << LEVEL_TARGET[current_level_index]
                     << "\033[0m       Hints: " << hints_left << endl;
                cout << setfill('=');
                cout << left << setw(BANNER_WIDTH) << "" << endl;
                cout << setfill(' ');

                // ===== SHOW SCREEN (D3): board =====
                cout << "     "; // column numbers (top)
                for (int c = 0; c < COLS; c++)
                {
                    cout << "  " << COLOUR_CODE[CLR_CYAN]
                         << c + 1
                         << COLOUR_CODE[CLR_RESET]
                         << "  ";
                }
                cout << "\n";
                for (int r = 0; r < ROWS; r++)
                {
                    for (int ln = 0; ln < 3; ln++)
                    {
                        if (ln == 1)
                            cout << "  " << COLOUR_CODE[CLR_CYAN] << r + 1 << COLOUR_CODE[CLR_RESET] << "  "; // row number on the middle line
                        else
                            cout << "     ";

                        for (int c = 0; c < COLS; c++)
                        {
                            int t = type[r][c];
                            bool arm_open[DIRS];
                            int arm_colour[DIRS];

                            // colour of each open arm
                            for (int d = 0; d < DIRS; d++)
                            {
                                arm_open[d] = BASE_OPEN[t][(d - rot[r][c] + 4) % 4];
                                arm_colour[d] = CLR_GREY;
                                if (arm_open[d])
                                {
                                    int nr = r + ROW_STEP[d];
                                    int nc = c + COL_STEP[d];
                                    bool connected = false;
                                    if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS)
                                        connected = BASE_OPEN[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];

                                    if (powered[r][c] && t != SOURCE && t != BATTERY)
                                        arm_colour[d] = connected ? CLR_YELLOW : CLR_RED; // red = energy stops here
                                    else if (powered[r][c])
                                        arm_colour[d] = connected ? CLR_YELLOW : CLR_GREY;
                                    else
                                        arm_colour[d] = connected ? CLR_WHITE : CLR_GREY;
                                }
                            }

                            // centre symbol and its colour
                            char centre;
                            int centre_colour;
                            if (t == SOURCE)
                            {
                                centre = 'S';
                                centre_colour = CLR_PURPLE;
                            }
                            else if (t == BATTERY)
                            {
                                centre = 'B';
                                centre_colour = powered[r][c] ? CLR_GREEN : CLR_BLUE;
                            }
                            else if (powered[r][c])
                            {
                                centre = '*';
                                centre_colour = CLR_YELLOW;
                            }
                            else if (t == STRAIGHT)
                            {
                                centre = (rot[r][c] % 2 == 0) ? '|' : '-';
                                centre_colour = CLR_WHITE;
                            }
                            else
                            {
                                centre = '+';
                                centre_colour = CLR_WHITE;
                            }

                            if (ln == 0 || ln == 2)
                            {
                                int arm = (ln == 0) ? UP : DOWN;
                                if (arm_open[arm])
                                    cout << "  " << COLOUR_CODE[arm_colour[arm]] << "|"
                                         << COLOUR_CODE[CLR_RESET] << "  ";
                                else
                                    cout << "     ";
                            }
                            else
                            {
                                if (arm_open[LEFT])
                                    cout << COLOUR_CODE[arm_colour[LEFT]] << "--" << COLOUR_CODE[CLR_RESET];
                                else
                                    cout << "  ";
                                cout << COLOUR_CODE[centre_colour] << centre << COLOUR_CODE[CLR_RESET];
                                if (arm_open[RIGHT])
                                    cout << COLOUR_CODE[arm_colour[RIGHT]] << "--" << COLOUR_CODE[CLR_RESET];
                                else
                                    cout << "  ";
                            }
                        }

                        if (ln == 1)
                            cout << "  " << COLOUR_CODE[CLR_CYAN] << r + 1 << COLOUR_CODE[CLR_RESET]; // row number on the right
                        cout << "\n";
                    }
                }

                cout << "     "; // column numbers (bottom)
                for (int c = 0; c < COLS; c++)
                {
                    cout << "  " << COLOUR_CODE[CLR_CYAN]
                         << c + 1
                         << COLOUR_CODE[CLR_RESET]
                         << "  ";
                }
                cout << "\n";

                // ===== SHOW SCREEN (D3): message and prompt =====
                int message_colour = CLR_RED;
                if (strncmp(message, "Hint:", 5) == 0)
                    message_colour = CLR_CYAN;
                else if (strncmp(message, "OK.", 3) == 0 || strncmp(message, "Level started", 13) == 0)
                    message_colour = CLR_WHITE;
                cout << "\n"
                     << COLOUR_CODE[message_colour] << message << COLOUR_CODE[CLR_RESET] << endl;
                if (show_help)
                {
                    cout << "COMMANDS:\n"
                            "  R row col          - Rotate tile clockwise (1 move)\n"
                            "  S row col U/D/L/R  - Swap tile with neighbour (1 move)\n"
                            "  H                  - Hint (free, limited)\n"
                            "  HELP               - This list (free)\n"
                            "  Q                  - Quit level (free, score not saved)\n"
                            "SYMBOLS:\n"
                            "  S source   B battery   * powered wire   | - straight wire   + corner, T or cross\n"
                            "  yellow arm = energy flows   red arm = energy stops here\n"
                            "  white arm = connected but no energy   grey arm = open side, no connection\n";
                    show_help = false;
                }
                cout << "Commands: R row col | S row col U/D/L/R | H | HELP | Q" << endl
                     << "> ";

                // ===== READ THE COMMAND (D4) =====
                // DUPLICATE 4 of 5: read one line (command)
                if (!cin.getline(line, LINE_SIZE))
                    return 0;
                message[0] = '\0';

                // split into words and make them upper case
                int token_count = 0;
                int pos = 0;
                int line_len = (int)strlen(line);
                while (pos < line_len)
                {
                    while (pos < line_len && line[pos] == ' ')
                        pos++;
                    if (pos >= line_len)
                    {
                        break;
                    }
                    int tlen = 0;
                    while (pos < line_len && line[pos] != ' ')
                    {
                        if (token_count < MAX_TOKENS && tlen < TOKEN_SIZE - 1)
                        {
                            char ch = line[pos];
                            if (ch >= 'a' && ch <= 'z')
                                ch = (char)(ch - 'a' + 'A');
                            tokens[token_count][tlen] = ch;
                            tlen++;
                        }
                        pos++;
                    }
                    if (token_count < MAX_TOKENS)
                        tokens[token_count][tlen] = '\0';
                    token_count++;
                }

                // the two numbers after the command word (words 2 and 3)
                int nums[2] = {0, 0};
                bool numbers_ok = (token_count >= 3);
                if (numbers_ok)
                {
                    for (int k = 0; k < 2; k++)
                    {
                        int tl = (int)strlen(tokens[k + 1]);
                        bool is_num = (tl >= 1);
                        int value = 0;
                        for (int i = 0; i < tl; i++)
                        {
                            if (tokens[k + 1][i] < '0' || tokens[k + 1][i] > '9')
                                is_num = false;
                            else
                                value = value * 10 + (tokens[k + 1][i] - '0');
                        }
                        if (!is_num)
                            numbers_ok = false;
                        nums[k] = value;
                    }
                }

                // ===== CHECK AND DO THE COMMAND (D4) =====
                bool accepted = false;

                if (token_count == 0)
                {
                    strcpy(message, "Type a command. HELP shows the list.");
                }
                else if (strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0)
                {
                    if (token_count != 3 || !numbers_ok)
                    {
                        strcpy(message, "Usage: R row col");
                    }
                    else
                    {
                        int r = nums[0] - 1; // typed 1 to 8, stored 0 to 7
                        int c = nums[1] - 1;
                        if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
                        {
                            strcpy(message, "Row and column must be 1 to 8.");
                        }
                        else if (type[r][c] == SOURCE || type[r][c] == BATTERY)
                        {
                            strcpy(message, "That tile is fixed and cannot be rotated.");
                        }
                        else if (type[r][c] == CROSS)
                        {
                            strcpy(message, "A cross looks the same in every direction, so rotating it does nothing.");
                        }
                        else
                        {
                            rot[r][c] = (rot[r][c] + 1) % DIRS;
                            char d1[2] = {(char)('0' + nums[0]), '\0'};
                            char d2[2] = {(char)('0' + nums[1]), '\0'};
                            strcpy(message, "OK. Rotated the tile at row ");
                            strcat(message, d1);
                            strcat(message, ", column ");
                            strcat(message, d2);
                            strcat(message, ".");
                            accepted = true;
                        }
                    }
                }
                else if (strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0)
                {
                    // direction word: U R D L or UP RIGHT DOWN LEFT
                    const char dir_word[DIRS][6] = {"UP", "RIGHT", "DOWN", "LEFT"};
                    int dir = -1;
                    if (token_count == 4)
                    {
                        for (int d = 0; d < DIRS; d++)
                        {
                            if (strcmp(tokens[3], dir_word[d]) == 0 ||
                                (tokens[3][0] == DIR_LETTER[d] && tokens[3][1] == '\0'))
                                dir = d;
                        }
                    }

                    if (token_count != 4 || !numbers_ok || dir == -1)
                    {
                        strcpy(message, "Usage: S row col U/D/L/R");
                    }
                    else
                    {
                        int r = nums[0] - 1;
                        int c = nums[1] - 1;
                        int nr = r + ROW_STEP[dir];
                        int nc = c + COL_STEP[dir];
                        if (r < 0 || r >= ROWS || c < 0 || c >= COLS ||
                            nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
                        {
                            strcpy(message, "Both tiles must be on the board.");
                        }
                        else if (type[r][c] == SOURCE || type[r][c] == BATTERY ||
                                 type[nr][nc] == SOURCE || type[nr][nc] == BATTERY)
                        {
                            strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
                        }
                        else
                        {
                            bool same_sides = true; // identical = all four open sides equal
                            for (int d = 0; d < DIRS; d++)
                            {
                                if (BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4] !=
                                    BASE_OPEN[type[nr][nc]][(d - rot[nr][nc] + 4) % 4])
                                    same_sides = false;
                            }
                            if (same_sides)
                            {
                                strcpy(message, "The two tiles are identical, so swapping them does nothing.");
                            }
                            else
                            {
                                int temp_type = type[r][c];
                                int temp_rot = rot[r][c];
                                type[r][c] = type[nr][nc];
                                rot[r][c] = rot[nr][nc];
                                type[nr][nc] = temp_type;
                                rot[nr][nc] = temp_rot;

                                char d1[2] = {(char)('0' + nums[0]), '\0'};
                                char d2[2] = {(char)('0' + nums[1]), '\0'};
                                char d3[2] = {DIR_LETTER[dir], '\0'};
                                strcpy(message, "OK. Swapped the tile at row ");
                                strcat(message, d1);
                                strcat(message, ", column ");
                                strcat(message, d2);
                                strcat(message, " with its neighbour (");
                                strcat(message, d3);
                                strcat(message, ").");
                                accepted = true;
                            }
                        }
                    }
                }
                else if (strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0)
                {
                    if (hints_left == 0)
                    {
                        strcpy(message, "No hints left in this level.");
                    }
                    else
                    {
                        hints_left--;

                        // ===== HINT SEARCH (D7) =====
                        int tiles_now = powered_tiles; // powered wire tiles on the real board
                        bool circuit_found = false;
                        int best_tiles = tiles_now; // a move must beat this to count as growth
                        int best_row = -1;
                        int best_col = -1;
                        int best_kind = -1; // 0 rotate, 1 swap right, 2 swap down
                        int t_type[ROWS][COLS];
                        int t_rot[ROWS][COLS];
                        bool t_powered[ROWS][COLS];

                        for (int hr = 0; hr < ROWS && !circuit_found; hr++)
                        {
                            for (int hc = 0; hc < COLS && !circuit_found; hc++)
                            {
                                for (int kind = 0; kind < 3 && !circuit_found; kind++)
                                {
                                    // copy the real board: the real board is never changed
                                    for (int a = 0; a < ROWS; a++)
                                        for (int b = 0; b < COLS; b++)
                                        {
                                            t_type[a][b] = type[a][b];
                                            t_rot[a][b] = rot[a][b];
                                        }

                                    // the neighbour cell for a swap
                                    int hr2 = hr;
                                    int hc2 = hc;
                                    if (kind == 1)
                                        hc2 = hc + 1;
                                    if (kind == 2)
                                        hr2 = hr + 1;

                                    // is this move legal? (same rules as D4)
                                    bool legal = false;
                                    if (kind == 0)
                                    {
                                        legal = (t_type[hr][hc] != SOURCE && t_type[hr][hc] != BATTERY &&
                                                 t_type[hr][hc] != CROSS);
                                    }
                                    else if (hr2 < ROWS && hc2 < COLS)
                                    {
                                        legal = (t_type[hr][hc] != SOURCE && t_type[hr][hc] != BATTERY &&
                                                 t_type[hr2][hc2] != SOURCE && t_type[hr2][hc2] != BATTERY);
                                        if (legal)
                                        {
                                            bool same_sides = true;
                                            for (int d = 0; d < DIRS; d++)
                                            {
                                                if (BASE_OPEN[t_type[hr][hc]][(d - t_rot[hr][hc] + 4) % 4] !=
                                                    BASE_OPEN[t_type[hr2][hc2]][(d - t_rot[hr2][hc2] + 4) % 4])
                                                    same_sides = false;
                                            }
                                            if (same_sides)
                                                legal = false;
                                        }
                                    }
                                    if (!legal)
                                        continue;

                                    // apply the move on the copy
                                    if (kind == 0)
                                    {
                                        t_rot[hr][hc] = (t_rot[hr][hc] + 1) % DIRS;
                                    }
                                    else
                                    {
                                        int temp_type = t_type[hr][hc];
                                        int temp_rot = t_rot[hr][hc];
                                        t_type[hr][hc] = t_type[hr2][hc2];
                                        t_rot[hr][hc] = t_rot[hr2][hc2];
                                        t_type[hr2][hc2] = temp_type;
                                        t_rot[hr2][hc2] = temp_rot;
                                    }

                                    // ===== NETWORK SEARCH (D5) on the copy =====
                                    // DUPLICATE 4 of 4: network search (hint, on the copy)
                                    for (int a = 0; a < ROWS; a++)
                                        for (int b = 0; b < COLS; b++)
                                            t_powered[a][b] = false;
                                    head = 0;
                                    tail = 0;
                                    int trial_tiles = 0;
                                    int trial_batteries = 0;

                                    for (int a = 0; a < ROWS; a++)
                                        for (int b = 0; b < COLS; b++)
                                            if (t_type[a][b] == SOURCE)
                                            {
                                                t_powered[a][b] = true;
                                                queue[tail] = a * COLS + b;
                                                tail++;
                                            }

                                    while (head < tail)
                                    {
                                        int cur = queue[head];
                                        head++;
                                        int cr = cur / COLS;
                                        int cc = cur % COLS;

                                        for (int d = 0; d < DIRS; d++)
                                        {
                                            int nr = cr + ROW_STEP[d];
                                            int nc = cc + COL_STEP[d];

                                            if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
                                                continue;
                                            if (t_powered[nr][nc])
                                                continue;

                                            bool open_here = BASE_OPEN[t_type[cr][cc]][(d - t_rot[cr][cc] + 4) % 4];
                                            int back = (d + 2) % 4;
                                            bool open_there = BASE_OPEN[t_type[nr][nc]][(back - t_rot[nr][nc] + 4) % 4];

                                            if (open_here && open_there)
                                            {
                                                t_powered[nr][nc] = true;
                                                queue[tail] = nr * COLS + nc;
                                                tail++;
                                            }
                                        }
                                    }

                                    for (int a = 0; a < ROWS; a++)
                                        for (int b = 0; b < COLS; b++)
                                            if (t_powered[a][b])
                                            {
                                                if (t_type[a][b] == BATTERY)
                                                    trial_batteries++;
                                                else if (t_type[a][b] != SOURCE)
                                                    trial_tiles++;
                                            }

                                    // judge the move
                                    if (trial_batteries > 0)
                                    {
                                        circuit_found = true; // first circuit wins: stop searching
                                        best_row = hr;
                                        best_col = hc;
                                        best_kind = kind;
                                    }
                                    else if (trial_tiles > best_tiles)
                                    {
                                        best_tiles = trial_tiles; // strictly more, so the first one stays on a tie
                                        best_row = hr;
                                        best_col = hc;
                                        best_kind = kind;
                                    }
                                }
                            }
                        }

                        // ===== BUILD THE HINT MESSAGE =====
                        if (best_kind == -1)
                        {
                            strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
                        }
                        else
                        {
                            char mv[10];
                            mv[0] = (best_kind == 0) ? 'R' : 'S';
                            mv[1] = ' ';
                            mv[2] = (char)('0' + best_row + 1);
                            mv[3] = ' ';
                            mv[4] = (char)('0' + best_col + 1);
                            if (best_kind == 0)
                            {
                                mv[5] = '\0';
                            }
                            else
                            {
                                mv[5] = ' ';
                                mv[6] = (best_kind == 1) ? 'R' : 'D';
                                mv[7] = '\0';
                            }

                            strcpy(message, "Hint: ");
                            strcat(message, mv);
                            if (circuit_found)
                            {
                                strcat(message, " completes a circuit.");
                            }
                            else
                            {
                                char nt[4];
                                if (best_tiles >= 10)
                                {
                                    nt[0] = (char)('0' + best_tiles / 10);
                                    nt[1] = (char)('0' + best_tiles % 10);
                                    nt[2] = '\0';
                                }
                                else
                                {
                                    nt[0] = (char)('0' + best_tiles);
                                    nt[1] = '\0';
                                }
                                strcat(message, " grows the powered network to ");
                                strcat(message, nt);
                                strcat(message, " tiles.");
                            }
                        }
                    }
                }
                else if (strcmp(tokens[0], "HELP") == 0)
                {
                    show_help = true;
                }
                else if (strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0)
                {
                    cout << "Quit this level? Your score will not be saved. (Y/N): ";
                    // DUPLICATE 5 of 5: read one line (quit answer)
                    if (!cin.getline(line, LINE_SIZE))
                        return 0;

                    // DUPLICATE 4 of 4: trim spaces at both ends of the answer
                    int answer_start = 0;
                    while (line[answer_start] == ' ')
                        answer_start++;
                    int answer_end = (int)strlen(line) - 1;
                    while (answer_end >= answer_start && line[answer_end] == ' ')
                        answer_end--;
                    int answer_len = 0;
                    for (int i = answer_start; i <= answer_end; i++)
                    {
                        line[answer_len] = line[i];
                        answer_len++;
                    }
                    line[answer_len] = '\0';

                    for (int i = 0; line[i] != '\0'; i++)
                    {
                        if (line[i] >= 'a' && line[i] <= 'z')
                            line[i] = (char)(line[i] - 'a' + 'A');
                    }
                    if (strcmp(line, "Y") == 0 || strcmp(line, "YES") == 0)
                        level_running = false; // quit: no score
                    else
                        strcpy(message, "OK. Back to the game.");
                }
                else
                {
                    strcpy(message, "Unknown command. Type HELP for the list.");
                }

                // ===== ACCEPTED MOVE =====
                if (accepted)
                {
                    moves_left--;

                    // ===== CASCADES AND SCORING (D6) =====
                    int stage = 0;
                    while (true)
                    {
                        // ===== NETWORK SEARCH (D5) =====
                        // DUPLICATE 3 of 4: network search (after the move and after each stage)
                        for (int r = 0; r < ROWS; r++)
                            for (int c = 0; c < COLS; c++)
                                powered[r][c] = false;
                        head = 0;
                        tail = 0;
                        powered_tiles = 0;
                        powered_batteries = 0;

                        for (int r = 0; r < ROWS; r++)
                            for (int c = 0; c < COLS; c++)
                                if (type[r][c] == SOURCE)
                                {
                                    powered[r][c] = true;
                                    queue[tail] = r * COLS + c;
                                    tail++;
                                }

                        while (head < tail)
                        {
                            int cur = queue[head];
                            head++;
                            int cr = cur / COLS;
                            int cc = cur % COLS;

                            for (int d = 0; d < DIRS; d++)
                            {
                                int nr = cr + ROW_STEP[d];
                                int nc = cc + COL_STEP[d];

                                if (nr < 0 || nr >= ROWS || nc < 0 || nc >= COLS)
                                    continue;
                                if (powered[nr][nc])
                                    continue;

                                bool open_here = BASE_OPEN[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
                                int back = (d + 2) % 4;
                                bool open_there = BASE_OPEN[type[nr][nc]][(back - rot[nr][nc] + 4) % 4];

                                if (open_here && open_there)
                                {
                                    powered[nr][nc] = true;
                                    queue[tail] = nr * COLS + nc;
                                    tail++;
                                }
                            }
                        }

                        for (int r = 0; r < ROWS; r++)
                            for (int c = 0; c < COLS; c++)
                                if (powered[r][c])
                                {
                                    if (type[r][c] == BATTERY)
                                        powered_batteries++;
                                    else if (type[r][c] != SOURCE)
                                        powered_tiles++;
                                }

                        // stop when no battery is powered or the stage limit is reached
                        if (powered_batteries == 0 || stage >= MAX_STAGES)
                            break;

                        // ===== ONE STAGE =====
                        stage++;
                        int multiplier = (stage < MAX_MULTIPLIER) ? stage : MAX_MULTIPLIER;
                        int points = powered_tiles * POINTS_PER_TILE * multiplier + powered_batteries * POINTS_BATTERY;
                        score += points;
                        cout << "\n"
                             << COLOUR_CODE[(stage == 1) ? CLR_GREEN : CLR_PURPLE]
                             << "Stage " << stage << " (x" << multiplier << "): "
                             << powered_tiles << " tiles x " << POINTS_PER_TILE << " x " << multiplier
                             << " + " << powered_batteries << " battery x " << POINTS_BATTERY
                             << " = " << points << " points"
                             << COLOUR_CODE[CLR_RESET] << "\n";

                        // replace every powered cell that is not S or B by a random tile
                        for (int r = 0; r < ROWS; r++)
                        {
                            for (int c = 0; c < COLS; c++)
                            {
                                if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY)
                                {
                                    // DUPLICATE 2 of 2: random tile (replacing powered tiles)
                                    int pick = rand() % PERCENT;
                                    if (pick < GEN_WEIGHT[0])
                                        type[r][c] = STRAIGHT;
                                    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1])
                                        type[r][c] = CORNER;
                                    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
                                        type[r][c] = TEE;
                                    else
                                        type[r][c] = CROSS;
                                    rot[r][c] = rand() % DIRS;
                                }
                            }
                        }
                    }

                    if (stage == 0)
                    {
                        strcat(message, " No circuit yet.");
                    }
                    else
                    {
                        if (stage > best_stage)
                            best_stage = stage;
                        if (stage >= 2)
                            cascade_count++;
                    }

                    // ===== WIN CHECK (D6): always before the loss check =====
                    if (score >= LEVEL_TARGET[current_level_index])
                    {
                        int bonus = moves_left * BONUS_PER_MOVE;
                        score += bonus;
                        int moves_used = LEVEL_MOVES[current_level_index] - moves_left;

                        cout << setfill('=');
                        cout << left << setw(BANNER_WIDTH) << "" << endl;
                        cout << setfill(' ');
                        cout << COLOUR_CODE[CLR_GREEN] << "LEVEL COMPLETE!" << COLOUR_CODE[CLR_RESET] << "\n"
                             << "Score: " << score << " (bonus " << bonus << ")\n"
                             << "Moves used: " << moves_used << "\n"
                             << "Best stage: " << best_stage << "\n"
                             << "Cascades: " << cascade_count << "\n";
                        cout << setfill('=');
                        cout << left << setw(BANNER_WIDTH) << "" << endl;
                        cout << setfill(' ');

                        // ===== ADD HIGH SCORE (D7) =====
                        // a new score goes after any equal scores, so only a strictly higher score moves ahead
                        int insert_at = high_score_count;
                        for (int i = 0; i < high_score_count; i++)
                        {
                            if (score > high_score_value[i])
                            {
                                insert_at = i;
                                break;
                            }
                        }

                        if (insert_at < MAX_SCORES) // not added if the table is full and the score is lowest
                        {
                            int last = (high_score_count < MAX_SCORES) ? high_score_count : MAX_SCORES - 1;
                            for (int i = last; i > insert_at; i--) // shift lower entries down by one
                            {
                                strcpy(high_score_name[i], high_score_name[i - 1]);
                                high_score_value[i] = high_score_value[i - 1];
                                high_score_level[i] = high_score_level[i - 1];
                            }
                            strcpy(high_score_name[insert_at], name);
                            high_score_value[insert_at] = score;
                            high_score_level[insert_at] = current_level_index + 1;
                            if (high_score_count < MAX_SCORES)
                                high_score_count++;
                            cout << "Your score entered the high-score table.\n";
                        }
                        else
                        {
                            cout << "Your score did not make the high-score table.\n";
                        }
                        level_running = false;
                    }
                    else if (moves_left == 0)
                    {
                        cout << setfill('=');
                        cout << left << setw(BANNER_WIDTH) << "" << endl;
                        cout << setfill(' ');
                        cout << COLOUR_CODE[CLR_RED] << "OUT OF MOVES" << COLOUR_CODE[CLR_RESET] << "\n"
                             << "Final score: " << score
                             << "  (target " << LEVEL_TARGET[current_level_index] << ")\n";
                        cout << setfill('=');
                        cout << left << setw(BANNER_WIDTH) << "" << endl;
                        cout << setfill(' ');
                        level_running = false;
                    }
                }
            }
        }
    }

    return 0;
}
