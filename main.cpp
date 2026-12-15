
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

const int SIZE = 9;
const int TOTAL_MINES = 10;

bool mines[SIZE][SIZE];
bool revealed[SIZE][SIZE];
bool flags[SIZE][SIZE];

int mineCounts[SIZE][SIZE];

// Initialize board
void initializeBoard()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            mines[i][j] = false;
            revealed[i][j] = false;
            flags[i][j] = false;
            mineCounts[i][j] = 0;
        }
    }
}

// Place 10 random mines
void placeMines()
{
    int count = 0;

    while (count < TOTAL_MINES)
    {
        int r = rand() % SIZE;
        int c = rand() % SIZE;

        if (!mines[r][c])
        {
            mines[r][c] = true;
            count++;
        }
    }
}

// Calculate nearby mines
void calculateNumbers()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            mineCounts[i][j] = 0;

            if (mines[i][j])
                continue;

            for (int r = i - 1; r <= i + 1; r++)
            {
                for (int c = j - 1; c <= j + 1; c++)
                {
                    if (r >= 0 && r < SIZE &&
                        c >= 0 && c < SIZE)
                    {
                        if (mines[r][c])
                            mineCounts[i][j]++;
                    }
                }
            }
        }
    }
}

// Display board
void showBoard(bool showMines = false)
{
    cout << "\n    ";

    for (int i = 1; i <= SIZE; i++)
        cout << i << " ";

    cout << "\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << i + 1 << " | ";

        for (int j = 0; j < SIZE; j++)
        {
            if (flags[i][j])
                cout << "F ";
            else if (revealed[i][j])
                cout << mineCounts[i][j] << " ";
            else if (showMines && mines[i][j])
                cout << "* ";
            else
                cout << "# ";
        }

        cout << "\n";
    }
}

// Reveal safe boxes
void revealCell(int r, int c)
{
    if (r < 0 || r >= SIZE ||
        c < 0 || c >= SIZE)
        return;

    if (revealed[r][c] || flags[r][c] || mines[r][c])
        return;

    revealed[r][c] = true;

    if (mineCounts[r][c] == 0)
    {
        for (int i = r - 1; i <= r + 1; i++)
        {
            for (int j = c - 1; j <= c + 1; j++)
            {
                revealCell(i, j);
            }
        }
    }
}

// Count revealed boxes
int countRevealed()
{
    int count = 0;

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (revealed[i][j])
                count++;
        }
    }

    return count;
}

// Count active flags
int countFlags()
{
    int count = 0;

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (flags[i][j])
                count++;
        }
    }

    return count;
}

// Game statistics screen
void showStatistics(int boxes, int flagCount, double seconds)
{
    int score = boxes * 10;

    cout << "\n";
    cout << "===== GAME STATISTICS =====\n\n";

    cout << "Total Boxes Revealed: " << boxes << "\n";
    cout << "Flags Used: " << flagCount << "\n";
    cout << "Time Taken: " << seconds << " Seconds\n";
    cout << "Final Score: " << score << "\n";

    cout << "\n===== THANK YOU =====\n";
}

// Main function
int main()
{
    srand(time(0));

    char playAgain;

    do
    {
        initializeBoard();
        placeMines();
        calculateNumbers();

        bool firstMove = true;
        bool hitMine = false;
        bool won = false;
        bool quitGame = false;

        time_t startTime = time(0);

        cout << "\n===== MINESWEEPER GAME =====\n";

        // Main game loop
        while (!hitMine && !won && !quitGame)
        {
            showBoard();

            char choice;

            cout << "\nR = Reveal";
            cout << "\nF = Flag";
            cout << "\nQ = Quit";
            cout << "\nEnter choice: ";

            cin >> choice;
            choice = toupper(choice);

            if (choice == 'Q')
            {
                quitGame = true;
                break;
            }

            if (choice != 'R' && choice != 'F')
            {
                cout << "Invalid choice!\n";
                continue;
            }

            int row, col;

            cout << "Enter row (1-9): ";
            cin >> row;

            cout << "Enter column (1-9): ";
            cin >> col;

            row--;
            col--;

            if (row < 0 || row >= SIZE ||
                col < 0 || col >= SIZE)
            {
                cout << "Invalid position!\n";
                continue;
            }

            // Flag system
            if (choice == 'F')
            {
                if (revealed[row][col])
                {
                    cout << "Box is already revealed!\n";
                }
                else
                {
                    flags[row][col] = !flags[row][col];

                    if (flags[row][col])
                        cout << "Flag placed!\n";
                    else
                        cout << "Flag removed!\n";
                }
            }

            // Reveal system
            else if (choice == 'R')
            {
                if (revealed[row][col] || flags[row][col])
                {
                    cout << "This box cannot be revealed!\n";
                    continue;
                }

                // First click protection
                if (firstMove)
                {
                    if (mines[row][col])
                    {
                        mines[row][col] = false;

                        int r, c;

                        do
                        {
                            r = rand() % SIZE;
                            c = rand() % SIZE;
                        }
                        while (mines[r][c] ||
                               flags[r][c] ||
                               (r == row && c == col));

                        mines[r][c] = true;

                        calculateNumbers();
                    }

                    firstMove = false;
                }

                if (mines[row][col])
                {
                    hitMine = true;
                }
                else
                {
                    revealCell(row, col);

                    if (countRevealed() == 71)
                    {
                        won = true;
                    }
                }
            }
        }
// Game Result

if (won)
{
    cout << "\nYOU WIN! Congratulations!\n";
}
else if (hitMine)
{
    cout << "\nGAME OVER! You hit a mine.\n";
}
else if (quitGame)
{
    cout << "\nGame ended by player.\n";
}

// Show final board
showBoard(true);

// Show statistics
time_t endTime = time(0);
double timeTaken = difftime(endTime, startTime);

showStatistics(
    countRevealed(),
    countFlags(),
    timeTaken
);$env:Path += ";C:\msys64\ucrt64\bin"

        // Play again
        cout << "\nDo you want to play again? (Y/N): ";
        cin >> playAgain;

        playAgain = toupper(playAgain);

    }
    while (playAgain == 'Y');

    cout << "\nThanks for playing!\n";

    return 0;
}