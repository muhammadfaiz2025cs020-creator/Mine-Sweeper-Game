
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int mines[9][9];
int numbers[9][9];
bool revealed[9][9];
bool flags[9][9];

void calculateNumbers()
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            numbers[i][j] = 0;

            if (mines[i][j] == 1)
                continue;

            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    int x = i + r;
                    int y = j + c;

                    if (x >= 0 && x < 9 && y >= 0 && y < 9)
                        numbers[i][j] += mines[x][y];
                }
            }
        }
    }
}

void openBox(int row, int col)
{
    if (row < 0 || row >= 9 || col < 0 || col >= 9)
        return;

    if (revealed[row][col] || flags[row][col] || mines[row][col] == 1)
        return;

    revealed[row][col] = true;

    if (numbers[row][col] == 0)
    {
        for (int r = -1; r <= 1; r++)
        {
            for (int c = -1; c <= 1; c++)
            {
                openBox(row + r, col + c);
            }
        }
    }
}

void showBoard(bool showMines = false)
{
    cout << "\n   ";

    for (int j = 0; j < 9; j++)
        cout << j + 1 << " ";

    cout << endl;

    for (int i = 0; i < 9; i++)
    {
        cout << i + 1 << "  ";

        for (int j = 0; j < 9; j++)
        {
            if (flags[i][j])
                cout << "F ";
            else if (revealed[i][j])
                cout << numbers[i][j] << " ";
            else if (showMines && mines[i][j] == 1)
                cout << "* ";
            else
                cout << "# ";
        }

        cout << endl;
    }
}

void startGame()
{
    for (int i = 0; i < 9; i++)
    {
        for (int j = 0; j < 9; j++)
        {
            mines[i][j] = 0;
            numbers[i][j] = 0;
            revealed[i][j] = false;
            flags[i][j] = false;
        }
    }

    int count = 0;

    while (count < 10)
    {
        int r = rand() % 9;
        int c = rand() % 9;

        if (mines[r][c] == 0)
        {
            mines[r][c] = 1;
            count++;
        }
    }

    calculateNumbers();

    int row, col;
    int safeBoxes = 0;
    bool gameOver = false;
    bool firstMove = true;

    while (!gameOver && safeBoxes < 71)
    {
        showBoard();

        char choice;

        cout << "\nR = Reveal, F = Flag, Q = Quit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 'Q' || choice == 'q')
            break;

        if (choice != 'R' && choice != 'r' &&
            choice != 'F' && choice != 'f')
        {
            cout << "Invalid choice!\n";
            continue;
        }

        cout << "Enter row (1-9): ";
        cin >> row;

        cout << "Enter column (1-9): ";
        cin >> col;

        if (row < 1 || row > 9 || col < 1 || col > 9)
        {
            cout << "Invalid position!\n";
            continue;
        }

        row--;
        col--;

        if (choice == 'F' || choice == 'f')
        {
            if (!revealed[row][col])
                flags[row][col] = !flags[row][col];
        }
        else
        {
            if (revealed[row][col] || flags[row][col])
                continue;

            if (firstMove && mines[row][col] == 1)
            {
                mines[row][col] = 0;

                int r, c;

                do
                {
                    r = rand() % 9;
                    c = rand() % 9;
                }
                while (mines[r][c] == 1 || (r == row && c == col));

                mines[r][c] = 1;
                calculateNumbers();
            }

            firstMove = false;

            if (mines[row][col] == 1)
            {
                gameOver = true;
            }
            else
            {
                openBox(row, col);
            }
        }

        safeBoxes = 0;

        for (int i = 0; i < 9; i++)
        {
            for (int j = 0; j < 9; j++)
            {
                if (revealed[i][j])
                    safeBoxes++;
            }
        }
    }

    showBoard(gameOver);
}

int main()
{
    srand(time(0));

    cout << "===== MINESWEEPER GAME =====\n";

    startGame();

    return 0;
}
