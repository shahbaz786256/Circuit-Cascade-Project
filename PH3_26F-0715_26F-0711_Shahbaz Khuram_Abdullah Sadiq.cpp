// ============================================================================
//  Name:        Shahbaz Khuram, Abdullah Sadiq
//  Roll number: 26F-0715       26F-0711
//  Phase:       3 (functions and high-score file)
//  Program:     Circuit Cascade, a puzzle game on an 8 by 8 board of wire tiles
// ============================================================================

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <fstream>
using namespace std;

// ============================================================================
//  CIRCUIT CASCADE  -  STARTER DATA (constants and tables only, no logic)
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
const char HIGHSCORE_FILE[] = "highscores.txt";

// ---------- Text input ----------
const int LINE_SIZE = 200;
const int MAX_TOKENS = 6;
const int TOKEN_SIZE = 20;
const int BANNER_WIDTH = 62;
const int PERCENT = 100;

// ---------- Test boards (for testing only) ----------
// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
// instead of random tiles. Set it back to 0 before you submit.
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

// ============================================================================
//  FUNCTION PROTOTYPES
// ============================================================================

// Input helpers
bool readLine(char line[]);
void trimSpaces(char text[]);
void toUpperText(char text[]);
int splitTokens(const char line[], char tokens[][TOKEN_SIZE]);
bool parseInt(const char text[], int &value);
bool isValidName(const char name[]);
bool readPlayerName(char name[]);
int readMenuChoice(int low, int high);
int parseDirection(const char token[]);

// Board and network
bool isInside(int r, int c);
bool opensToward(int tile_type, int tile_rot, int dir);
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir);
void randomTile(int &tile_type, int &tile_rot);
void copyBoard(const int src_type[][COLS], const int src_rot[][COLS],
               int dst_type[][COLS], int dst_rot[][COLS]);
void startLevel(int level, int type[][COLS], int rot[][COLS]);
int findNetwork(const int type[][COLS], const int rot[][COLS],
                bool powered[][COLS], int &batteries);

// Moves, cascades and hints
bool checkRotate(const int type[][COLS], int r, int c, char message[]);
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[]);
void doRotate(int rot[][COLS], int r, int c);
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir);
int resolveCascades(int type[][COLS], int rot[][COLS], int &score, int &best_stage);
bool findHint(const int type[][COLS], const int rot[][COLS], char message[]);

// Screens, high scores and game flow
void showBanner();
void showMainMenu();
int chooseLevel();
void showHowToPlay();
void showHelp();
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS]);
void displayScreen(int level, const char name[], int moves_left, int score, int hints_left,
                   const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
                   const char message[], bool show_help);
bool addHighScore(char high_score_name[][NAME_SIZE], int high_score_value[],
                  int high_score_level[], int &high_score_count,
                  const char name[], int score, int level);
void showHighScores(const char high_score_name[][NAME_SIZE], const int high_score_value[],
                    const int high_score_level[], int high_score_count);
bool loadHighScores(char high_score_name[][NAME_SIZE], int high_score_value[],
                    int high_score_level[], int &high_score_count);
void saveHighScores(const char high_score_name[][NAME_SIZE], const int high_score_value[],
                    const int high_score_level[], int high_score_count);
int playLevel(int level, const char name[], int &final_score);
bool handlePlayChoice(const char name[], char high_score_name[][NAME_SIZE],
                      int high_score_value[], int high_score_level[], int &high_score_count);

// ============================================================================
//  MAIN (under 40 lines, no game logic)
// ============================================================================
int main()
{
    system("");
    srand((unsigned)time(0));
    showBanner();

    char name[NAME_SIZE];
    char high_score_name[MAX_SCORES][NAME_SIZE] = {0};
    int high_score_value[MAX_SCORES] = {0};
    int high_score_level[MAX_SCORES] = {0};
    int high_score_count = 0;

    loadHighScores(high_score_name, high_score_value, high_score_level, high_score_count);
    if (!readPlayerName(name))
        return 0;

    while (true)
    {
        showMainMenu();
        int main_choice = readMenuChoice(0, 3);
        if (main_choice <= 0)
            break;
        if (main_choice == 1 && !handlePlayChoice(name, high_score_name, high_score_value,
                                                  high_score_level, high_score_count))
            break;
        else if (main_choice == 2)
            showHowToPlay();
        else if (main_choice == 3)
            showHighScores(high_score_name, high_score_value, high_score_level, high_score_count);
    }
    return 0;
}

// ============================================================================
//  INPUT FUNCTIONS
// ============================================================================

// Read one line from standard input. Returns false if input ended.
bool readLine(char line[])
{
    if (!cin.getline(line, LINE_SIZE))
        return false;
    return true;
}

// Remove leading and trailing spaces from text in place.
void trimSpaces(char text[])
{
    int start = 0;
    while (text[start] == ' ')
        start++;

    int end = (int)strlen(text) - 1;
    while (end >= start && text[end] == ' ')
        end--;

    int k = 0;
    for (int i = start; i <= end; i++)
    {
        text[k] = text[i];
        k++;
    }
    text[k] = '\0';
}

// Convert all lowercase letters in text to uppercase.
void toUpperText(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
            text[i] = (char)(text[i] - 'a' + 'A');
    }
}

// Split line by spaces into uppercase words in tokens. Returns token count.
int splitTokens(const char line[], char tokens[][TOKEN_SIZE])
{
    int token_count = 0;
    int pos = 0;
    int line_len = (int)strlen(line);

    while (pos < line_len)
    {
        while (pos < line_len && line[pos] == ' ')
            pos++;
        if (pos >= line_len)
            break;

        int tlen = 0;
        while (pos < line_len && line[pos] != ' ')
        {
            if (token_count < MAX_TOKENS && tlen < TOKEN_SIZE - 1)
            {
                tokens[token_count][tlen] = line[pos];
                tlen++;
            }
            pos++;
        }
        if (token_count < MAX_TOKENS)
        {
            tokens[token_count][tlen] = '\0';
            toUpperText(tokens[token_count]);
        }
        token_count++;
    }
    return token_count;
}

// Convert a non-empty digit string to an integer. Returns false if invalid.
bool parseInt(const char text[], int &value)
{
    int len = (int)strlen(text);
    if (len < 1 || len > 9)
        return false;

    int result = 0;
    for (int i = 0; i < len; i++)
    {
        if (text[i] < '0' || text[i] > '9')
            return false;
        result = result * 10 + (text[i] - '0');
    }
    value = result;
    return true;
}

// Check whether name has 1..20 chars, only letters/digits/spaces, and >= 1 letter.
bool isValidName(const char name[])
{
    int len = (int)strlen(name);
    if (len < 1 || len > NAME_SIZE - 1)
        return false;

    int letter = 0;
    for (int i = 0; i < len; i++)
    {
        char ch = name[i];
        bool is_alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool is_digit = (ch >= '0' && ch <= '9');
        if (is_alpha)
            letter++;
        else if (!is_digit && ch != ' ')
            return false;
    }
    return letter >= 1;
}

// Prompt until a valid player name is entered. Returns false on end of input.
bool readPlayerName(char name[])
{
    char line[LINE_SIZE];
    while (true)
    {
        cout << "Enter your name: ";
        if (!readLine(line))
            return false;

        trimSpaces(line);
        if (isValidName(line))
        {
            strcpy(name, line);
            cout << "Welcome, " << name << "!" << endl;
            return true;
        }
        cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter." << endl;
    }
}

// Read a menu number between low and high. Returns -1 on end of input.
int readMenuChoice(int low, int high)
{
    char line[LINE_SIZE];
    while (true)
    {
        cout << "Choice: ";
        if (!readLine(line))
            return -1;

        trimSpaces(line);
        int choice = 0;
        if (!parseInt(line, choice))
            cout << "Please type a number.\n";
        else if (choice < low || choice > high)
            cout << "Please choose a number from " << low << " to " << high << ".\n";
        else
            return choice;
    }
}

// Convert a direction token (U/R/D/L or UP/RIGHT/DOWN/LEFT) to 0..3, or -1.
int parseDirection(const char token[])
{
    const char dir_word[DIRS][6] = {"UP", "RIGHT", "DOWN", "LEFT"};
    for (int d = 0; d < DIRS; d++)
    {
        if (strcmp(token, dir_word[d]) == 0 ||
            (token[0] == DIR_LETTER[d] && token[1] == '\0'))
            return d;
    }
    return -1;
}

// ============================================================================
//  BOARD AND NETWORK FUNCTIONS
// ============================================================================

// Return true if (r, c) is inside the 8x8 board.
bool isInside(int r, int c)
{
    return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

// Return true if a tile of tile_type and tile_rot has an open arm toward dir.
bool opensToward(int tile_type, int tile_rot, int dir)
{
    return BASE_OPEN[tile_type][(dir - tile_rot + 4) % 4];
}

// Return true if (r, c) connects to its neighbour in direction dir.
bool isConnected(const int type[][COLS], const int rot[][COLS], int r, int c, int dir)
{
    int nr = r + ROW_STEP[dir];
    int nc = c + COL_STEP[dir];
    if (!isInside(nr, nc))
        return false;

    int back = (dir + 2) % 4;
    return opensToward(type[r][c], rot[r][c], dir) &&
           opensToward(type[nr][nc], rot[nr][nc], back);
}

// Pick a weighted random wire tile and random rotation 0..3.
void randomTile(int &tile_type, int &tile_rot)
{
    int pick = rand() % PERCENT;
    if (pick < GEN_WEIGHT[0])
        tile_type = STRAIGHT;
    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1])
        tile_type = CORNER;
    else if (pick < GEN_WEIGHT[0] + GEN_WEIGHT[1] + GEN_WEIGHT[2])
        tile_type = TEE;
    else
        tile_type = CROSS;
    tile_rot = rand() % DIRS;
}

// Copy tile types and rotations from src arrays to dst arrays.
void copyBoard(const int src_type[][COLS], const int src_rot[][COLS],
               int dst_type[][COLS], int dst_rot[][COLS])
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
        {
            dst_type[r][c] = src_type[r][c];
            dst_rot[r][c] = src_rot[r][c];
        }
}

// Fill the board for level (0..2) with no powered battery at the start.
void startLevel(int level, int type[][COLS], int rot[][COLS])
{
    bool powered[ROWS][COLS];
    int dummy_tiles = 0;
    int batteries = 0;

    for (int tries = 0; tries < START_TRIES; tries++)
    {
        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                char ch = LEVEL_LAYOUT[level][i][j];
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
                    randomTile(type[i][j], rot[i][j]);

                if (DEV_TEST >= 1)
                {
                    int board_index = DEV_TEST - 1;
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
        dummy_tiles = findNetwork(type, rot, powered, batteries);
        if (batteries == 0)
            break;
    }
    (void)dummy_tiles;
}

// Search from SOURCE; mark powered cells, set batteries, return powered wire tiles.
int findNetwork(const int type[][COLS], const int rot[][COLS],
                bool powered[][COLS], int &batteries)
{
    int queue[CELLS];
    int head = 0;
    int tail = 0;

    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
        {
            powered[r][c] = false;
            if (type[r][c] == SOURCE)
            {
                powered[r][c] = true;
                queue[tail] = r * COLS + c;
                tail++;
            }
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
            if (isInside(nr, nc) && !powered[nr][nc] && isConnected(type, rot, cr, cc, d))
            {
                powered[nr][nc] = true;
                queue[tail] = nr * COLS + nc;
                tail++;
            }
        }
    }

    int tiles = 0;
    batteries = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            if (powered[r][c])
            {
                if (type[r][c] == BATTERY)
                    batteries++;
                else if (type[r][c] != SOURCE)
                    tiles++;
            }
    return tiles;
}

// ============================================================================
//  MOVES, CASCADES AND HINTS
// ============================================================================

// Check if rotating (r, c) is legal. Sets message and returns false if not.
bool checkRotate(const int type[][COLS], int r, int c, char message[])
{
    if (!isInside(r, c))
    {
        strcpy(message, "Row and column must be 1 to 8.");
        return false;
    }
    if (type[r][c] == SOURCE || type[r][c] == BATTERY)
    {
        strcpy(message, "That tile is fixed and cannot be rotated.");
        return false;
    }
    if (type[r][c] == CROSS)
    {
        strcpy(message, "A cross looks the same in every direction, so rotating it does nothing.");
        return false;
    }
    return true;
}

// Check if swapping (r, c) with neighbour in dir is legal. Sets message on failure.
bool checkSwap(const int type[][COLS], const int rot[][COLS], int r, int c, int dir, char message[])
{
    int nr = r + ROW_STEP[dir];
    int nc = c + COL_STEP[dir];
    if (!isInside(r, c) || !isInside(nr, nc))
    {
        strcpy(message, "Both tiles must be on the board.");
        return false;
    }
    if (type[r][c] == SOURCE || type[r][c] == BATTERY ||
        type[nr][nc] == SOURCE || type[nr][nc] == BATTERY)
    {
        strcpy(message, "Fixed tiles (S and B) cannot be swapped.");
        return false;
    }

    bool same_sides = true;
    for (int d = 0; d < DIRS; d++)
    {
        if (opensToward(type[r][c], rot[r][c], d) != opensToward(type[nr][nc], rot[nr][nc], d))
            same_sides = false;
    }
    if (same_sides)
    {
        strcpy(message, "The two tiles are identical, so swapping them does nothing.");
        return false;
    }
    return true;
}

// Rotate the tile at (r, c) clockwise by one quarter turn.
void doRotate(int rot[][COLS], int r, int c)
{
    rot[r][c] = (rot[r][c] + 1) % DIRS;
}

// Swap the tile at (r, c) with its neighbour in direction dir.
void doSwap(int type[][COLS], int rot[][COLS], int r, int c, int dir)
{
    int nr = r + ROW_STEP[dir];
    int nc = c + COL_STEP[dir];
    int temp_type = type[r][c];
    int temp_rot = rot[r][c];
    type[r][c] = type[nr][nc];
    rot[r][c] = rot[nr][nc];
    type[nr][nc] = temp_type;
    rot[nr][nc] = temp_rot;
}

// Run up to MAX_STAGES cascade stages, updating score and best_stage. Returns stages.
int resolveCascades(int type[][COLS], int rot[][COLS], int &score, int &best_stage)
{
    bool powered[ROWS][COLS];
    int stage = 0;

    while (true)
    {
        int powered_batteries = 0;
        int powered_tiles = findNetwork(type, rot, powered, powered_batteries);
        if (powered_batteries == 0 || stage >= MAX_STAGES)
            break;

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

        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY)
                    randomTile(type[r][c], rot[r][c]);
    }

    if (stage > best_stage)
        best_stage = stage;
    return stage;
}

// Search on a board copy for the best single move and write the hint into message.
bool findHint(const int type[][COLS], const int rot[][COLS], char message[])
{
    bool t_powered[ROWS][COLS];
    int dummy_batteries = 0;
    int tiles_now = findNetwork(type, rot, t_powered, dummy_batteries);

    bool circuit_found = false;
    int best_tiles = tiles_now;
    int best_row = -1, best_col = -1, best_kind = -1;
    int t_type[ROWS][COLS], t_rot[ROWS][COLS];
    char dummy_msg[LINE_SIZE];

    for (int hr = 0; hr < ROWS && !circuit_found; hr++)
    {
        for (int hc = 0; hc < COLS && !circuit_found; hc++)
        {
            for (int kind = 0; kind < 3 && !circuit_found; kind++)
            {
                copyBoard(type, rot, t_type, t_rot);
                bool legal = false;
                if (kind == 0)
                    legal = checkRotate(t_type, hr, hc, dummy_msg);
                else
                {
                    int dir = (kind == 1) ? RIGHT : DOWN;
                    legal = checkSwap(t_type, t_rot, hr, hc, dir, dummy_msg);
                }
                if (!legal)
                    continue;

                if (kind == 0)
                    doRotate(t_rot, hr, hc);
                else
                    doSwap(t_type, t_rot, hr, hc, (kind == 1) ? RIGHT : DOWN);

                int trial_batteries = 0;
                int trial_tiles = findNetwork(t_type, t_rot, t_powered, trial_batteries);
                if (trial_batteries > 0)
                {
                    circuit_found = true;
                    best_row = hr;
                    best_col = hc;
                    best_kind = kind;
                }
                else if (trial_tiles > best_tiles)
                {
                    best_tiles = trial_tiles;
                    best_row = hr;
                    best_col = hc;
                    best_kind = kind;
                }
            }
        }
    }

    if (best_kind == -1)
    {
        strcpy(message, "Hint: no single move helps. Try to build a path toward a battery.");
        return false;
    }

    char mv[10];
    mv[0] = (best_kind == 0) ? 'R' : 'S';
    mv[1] = ' ';
    mv[2] = (char)('0' + best_row + 1);
    mv[3] = ' ';
    mv[4] = (char)('0' + best_col + 1);
    if (best_kind == 0)
        mv[5] = '\0';
    else
    {
        mv[5] = ' ';
        mv[6] = (best_kind == 1) ? 'R' : 'D';
        mv[7] = '\0';
    }

    strcpy(message, "Hint: ");
    strcat(message, mv);
    if (circuit_found)
        strcat(message, " completes a circuit.");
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
    return true;
}

// ============================================================================
//  SCREENS, HIGH SCORES AND GAME FLOW
// ============================================================================

// Print the game title banner.
void showBanner()
{
    cout << setfill('=');
    cout << left << setw(BANNER_WIDTH) << "" << endl;
    cout << setfill(' ');
    cout << "\033[1;93m  C I R C U I T   C A S C A D E \033[0m" << endl;
    cout << "  Connect the source to the batteries. Trigger cascades." << endl;
    cout << setfill('=');
    cout << left << setw(BANNER_WIDTH) << "" << endl;
    cout << setfill(' ');
}

// Print the main menu options.
void showMainMenu()
{
    cout << "\nMAIN MENU\n"
            "  1  Play a level\n"
            "  2  How to play\n"
            "  3  High scores\n"
            "  0  Exit\n";
}

// Display the level menu and return the player's choice (0..LEVELS, or -1 on EOF).
int chooseLevel()
{
    cout << "\nCHOOSE A LEVEL\n";
    for (int i = 0; i < LEVELS; i++)
    {
        cout << "  " << (i + 1) << "  " << left << setw(13) << LEVEL_NAME[i]
             << " moves " << setw(3) << LEVEL_MOVES[i]
             << " target " << right << setw(4) << LEVEL_TARGET[i]
             << "   hints " << LEVEL_HINTS[i] << "\n";
    }
    cout << "  0  Back\n";
    return readMenuChoice(0, LEVELS);
}

// Print the rules and commands screen.
void showHowToPlay()
{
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

// Print the in-game command and symbol reference.
void showHelp()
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
}

// Draw the 8x8 board with row/column numbers and colours.
void displayBoard(const int type[][COLS], const int rot[][COLS], const bool powered[][COLS])
{
    cout << "     ";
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

                for (int d = 0; d < DIRS; d++)
                {
                    arm_open[d] = opensToward(t, rot[r][c], d);
                    arm_colour[d] = CLR_GREY;
                    if (arm_open[d])
                    {
                        bool connected = isConnected(type, rot, r, c, d);
                        if (powered[r][c] && t != SOURCE && t != BATTERY)
                            arm_colour[d] = connected ? CLR_YELLOW : CLR_RED;
                        else if (powered[r][c])
                            arm_colour[d] = connected ? CLR_YELLOW : CLR_GREY;
                        else
                            arm_colour[d] = connected ? CLR_WHITE : CLR_GREY;
                    }
                }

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
                        cout << "  " << COLOUR_CODE[arm_colour[arm]] << "|" << COLOUR_CODE[CLR_RESET] << "  ";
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

    cout << "     ";
    for (int c = 0; c < COLS; c++)
    {
        cout << "  " << COLOUR_CODE[CLR_CYAN]
             << c + 1
             << COLOUR_CODE[CLR_RESET]
             << "  ";
    }
    cout << "\n";
}

// Draw the level header, board, message, optional help and prompt.
void displayScreen(int level, const char name[], int moves_left, int score, int hints_left,
                   const int type[][COLS], const int rot[][COLS], const bool powered[][COLS],
                   const char message[], bool show_help)
{
    cout << setfill('=');
    cout << left << setw(BANNER_WIDTH) << "" << endl;
    cout << setfill(' ');
    cout << "Level " << level + 1 << ": " << LEVEL_NAME[level]
         << "         Player: " << name << "\n";
    cout << "Moves left: " << moves_left << "/" << LEVEL_MOVES[level]
         << "       Score: \033[1;93m" << score << "/" << LEVEL_TARGET[level]
         << "\033[0m       Hints: " << hints_left << endl;
    cout << setfill('=');
    cout << left << setw(BANNER_WIDTH) << "" << endl;
    cout << setfill(' ');

    displayBoard(type, rot, powered);

    int message_colour = CLR_RED;
    if (strncmp(message, "Hint:", 5) == 0)
        message_colour = CLR_CYAN;
    else if (strncmp(message, "OK.", 3) == 0 || strncmp(message, "Level started", 13) == 0)
        message_colour = CLR_WHITE;
    cout << "\n"
         << COLOUR_CODE[message_colour] << message << COLOUR_CODE[CLR_RESET] << endl;
    if (show_help)
        showHelp();
    cout << "Commands: R row col | S row col U/D/L/R | H | HELP | Q" << endl
         << "> ";
}

// Insert a score in descending order (after equal scores). Returns false if not added.
bool addHighScore(char high_score_name[][NAME_SIZE], int high_score_value[],
                  int high_score_level[], int &high_score_count,
                  const char name[], int score, int level)
{
    int insert_at = high_score_count;
    for (int i = 0; i < high_score_count; i++)
    {
        if (score > high_score_value[i])
        {
            insert_at = i;
            break;
        }
    }

    if (insert_at >= MAX_SCORES)
        return false;

    int last = (high_score_count < MAX_SCORES) ? high_score_count : MAX_SCORES - 1;
    for (int i = last; i > insert_at; i--)
    {
        strcpy(high_score_name[i], high_score_name[i - 1]);
        high_score_value[i] = high_score_value[i - 1];
        high_score_level[i] = high_score_level[i - 1];
    }
    strcpy(high_score_name[insert_at], name);
    high_score_value[insert_at] = score;
    high_score_level[insert_at] = level;
    if (high_score_count < MAX_SCORES)
        high_score_count++;
    return true;
}

// Print the high-score table.
void showHighScores(const char high_score_name[][NAME_SIZE], const int high_score_value[],
                    const int high_score_level[], int high_score_count)
{
    if (high_score_count == 0)
    {
        cout << "\nNo levels completed yet.\n";
        return;
    }
    cout << "\nHIGH SCORES\n";
    cout << left << setw(6) << "Rank" << setw(22) << "Name"
         << setw(8) << "Score" << "Level\n";
    for (int i = 0; i < high_score_count; i++)
    {
        cout << left << setw(6) << (i + 1) << setw(22) << high_score_name[i]
             << setw(8) << high_score_value[i] << high_score_level[i] << "\n";
    }
}

// Load high scores from HIGHSCORE_FILE (all or nothing). Returns true if loaded.
bool loadHighScores(char high_score_name[][NAME_SIZE], int high_score_value[],
                    int high_score_level[], int &high_score_count)
{
    high_score_count = 0;
    ifstream in(HIGHSCORE_FILE);
    if (!in.is_open())
        return false;

    char tmp_names[MAX_SCORES][NAME_SIZE];
    int tmp_scores[MAX_SCORES];
    int tmp_levels[MAX_SCORES];
    int tmp_count = 0;

    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    bool ok = true;

    if (!in.getline(line, LINE_SIZE))
        ok = false;
    else
    {
        trimSpaces(line);
        if (!parseInt(line, tmp_count) || tmp_count < 0 || tmp_count > MAX_SCORES)
            ok = false;
    }

    for (int i = 0; i < tmp_count && ok; i++)
    {
        if (!in.getline(tmp_names[i], NAME_SIZE) || !isValidName(tmp_names[i]))
        {
            ok = false;
            break;
        }
        if (!in.getline(line, LINE_SIZE))
        {
            ok = false;
            break;
        }
        int n_tok = splitTokens(line, tokens);
        if (n_tok != 2 || !parseInt(tokens[0], tmp_scores[i]) ||
            !parseInt(tokens[1], tmp_levels[i]) ||
            tmp_scores[i] < 0 || tmp_levels[i] < 1 || tmp_levels[i] > LEVELS)
        {
            ok = false;
            break;
        }
    }

    in.close();
    if (!ok)
    {
        cout << "Warning: highscores.txt is damaged. Starting with an empty high-score table.\n";
        high_score_count = 0;
        return false;
    }

    for (int i = 0; i < tmp_count; i++)
        addHighScore(high_score_name, high_score_value, high_score_level, high_score_count,
                     tmp_names[i], tmp_scores[i], tmp_levels[i]);
    return true;
}

// Save the high-score table to HIGHSCORE_FILE.
void saveHighScores(const char high_score_name[][NAME_SIZE], const int high_score_value[],
                    const int high_score_level[], int high_score_count)
{
    ofstream out(HIGHSCORE_FILE);
    if (!out.is_open())
        return;

    out << high_score_count << "\n";
    for (int i = 0; i < high_score_count; i++)
        out << high_score_name[i] << "\n"
            << high_score_value[i] << " " << high_score_level[i] << "\n";
    out.close();
}

// Run one complete level. Returns 1 on win, 0 on loss, -1 on quit, -2 on EOF.
int playLevel(int level, const char name[], int &final_score)
{
    int type[ROWS][COLS], rot[ROWS][COLS];
    bool powered[ROWS][COLS];
    char line[LINE_SIZE];
    char tokens[MAX_TOKENS][TOKEN_SIZE];
    char message[LINE_SIZE] = "Level started. Type a command.";

    int moves_left = LEVEL_MOVES[level];
    int hints_left = LEVEL_HINTS[level];
    int score = 0;
    int best_stage = 0;
    int cascade_count = 0;
    bool show_help = false;

    startLevel(level, type, rot);

    while (true)
    {
        int powered_batteries = 0;
        findNetwork(type, rot, powered, powered_batteries);
        displayScreen(level, name, moves_left, score, hints_left,
                      type, rot, powered, message, show_help);
        show_help = false;

        if (!readLine(line))
            return -2;
        message[0] = '\0';

        int token_count = splitTokens(line, tokens);
        int nums[2] = {0, 0};
        bool numbers_ok = (token_count >= 3) &&
                          parseInt(tokens[1], nums[0]) && parseInt(tokens[2], nums[1]);
        bool accepted = false;

        if (token_count == 0)
            strcpy(message, "Type a command. HELP shows the list.");
        else if (strcmp(tokens[0], "R") == 0 || strcmp(tokens[0], "ROTATE") == 0)
        {
            if (token_count != 3 || !numbers_ok)
                strcpy(message, "Usage: R row col");
            else if (checkRotate(type, nums[0] - 1, nums[1] - 1, message))
            {
                doRotate(rot, nums[0] - 1, nums[1] - 1);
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
        else if (strcmp(tokens[0], "S") == 0 || strcmp(tokens[0], "SWAP") == 0)
        {
            int dir = (token_count == 4) ? parseDirection(tokens[3]) : -1;
            if (token_count != 4 || !numbers_ok || dir == -1)
                strcpy(message, "Usage: S row col U/D/L/R");
            else if (checkSwap(type, rot, nums[0] - 1, nums[1] - 1, dir, message))
            {
                doSwap(type, rot, nums[0] - 1, nums[1] - 1, dir);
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
        else if (strcmp(tokens[0], "H") == 0 || strcmp(tokens[0], "HINT") == 0)
        {
            if (hints_left == 0)
                strcpy(message, "No hints left in this level.");
            else
            {
                hints_left--;
                findHint(type, rot, message);
            }
        }
        else if (strcmp(tokens[0], "HELP") == 0)
            show_help = true;
        else if (strcmp(tokens[0], "Q") == 0 || strcmp(tokens[0], "QUIT") == 0)
        {
            cout << "Quit this level? Your score will not be saved. (Y/N): ";
            if (!readLine(line))
                return -2;
            trimSpaces(line);
            toUpperText(line);
            if (strcmp(line, "Y") == 0 || strcmp(line, "YES") == 0)
                return -1;
            strcpy(message, "OK. Back to the game.");
        }
        else
            strcpy(message, "Unknown command. Type HELP for the list.");

        if (accepted)
        {
            moves_left--;
            int stage = resolveCascades(type, rot, score, best_stage);
            if (stage == 0)
                strcat(message, " No circuit yet.");
            else if (stage >= 2)
                cascade_count++;

            if (score >= LEVEL_TARGET[level])
            {
                int bonus = moves_left * BONUS_PER_MOVE;
                score += bonus;
                int moves_used = LEVEL_MOVES[level] - moves_left;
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
                final_score = score;
                return 1;
            }
            if (moves_left == 0)
            {
                cout << setfill('=');
                cout << left << setw(BANNER_WIDTH) << "" << endl;
                cout << setfill(' ');
                cout << COLOUR_CODE[CLR_RED] << "OUT OF MOVES" << COLOUR_CODE[CLR_RESET] << "\n"
                     << "Final score: " << score
                     << "  (target " << LEVEL_TARGET[level] << ")\n";
                cout << setfill('=');
                cout << left << setw(BANNER_WIDTH) << "" << endl;
                cout << setfill(' ');
                final_score = score;
                return 0;
            }
        }
    }
}

// Handle level selection, running a level, and saving high scores. Returns false on EOF.
bool handlePlayChoice(const char name[], char high_score_name[][NAME_SIZE],
                      int high_score_value[], int high_score_level[], int &high_score_count)
{
    int level_choice = chooseLevel();
    if (level_choice < 0)
        return false;
    if (level_choice == 0)
        return true;

    int final_score = 0;
    int result = playLevel(level_choice - 1, name, final_score);
    if (result == -2)
        return false;
    if (result == 1)
    {
        if (addHighScore(high_score_name, high_score_value, high_score_level, high_score_count,
                         name, final_score, level_choice))
        {
            saveHighScores(high_score_name, high_score_value, high_score_level, high_score_count);
            cout << "Your score entered the high-score table.\n";
        }
        else
            cout << "Your score did not make the high-score table.\n";
    }
    return true;
}
