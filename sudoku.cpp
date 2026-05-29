#include <iostream>
using namespace std;

class SudokuGame
{
private:
    static const int SIZE = 9;

    int board[SIZE][SIZE] =
    {
        {5,3,0,0,7,0,0,0,0},
        {6,0,0,1,9,5,0,0,0},
        {0,9,8,0,0,0,0,6,0},
        {8,0,0,0,6,0,0,0,3},
        {4,0,0,8,0,3,0,0,1},
        {7,0,0,0,2,0,0,0,6},
        {0,6,0,0,0,0,2,8,0},
        {0,0,0,4,1,9,0,0,5},
        {0,0,0,0,8,0,0,7,9}
    };

    bool fixed[SIZE][SIZE];

public:
    SudokuGame()
    {
        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                fixed[i][j] = (board[i][j] != 0);
            }
        }
    }

    void displayBoard()
    {
        cout << "\n   1 2 3   4 5 6   7 8 9\n";

        for (int i = 0; i < SIZE; i++)
        {
            if (i % 3 == 0)
                cout << "  -----------------------\n";

            cout << i + 1 << " ";

            for (int j = 0; j < SIZE; j++)
            {
                if (j % 3 == 0)
                    cout << "| ";

                if (board[i][j] == 0)
                    cout << ". ";
                else
                    cout << board[i][j] << " ";
            }

            cout << "|\n";
        }

        cout << "  -----------------------\n";
    }

    bool isSafe(int row, int col, int num)
    {
        for (int i = 0; i < SIZE; i++)
        {
            if (board[row][i] == num)
                return false;

            if (board[i][col] == num)
                return false;
        }

        int startRow = row - row % 3;
        int startCol = col - col % 3;

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[startRow + i][startCol + j] == num)
                    return false;
            }
        }

        return true;
    }

    bool isComplete()
    {
        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                if (board[i][j] == 0)
                    return false;
            }
        }

        return true;
    }

    void play()
    {
        int row, col, num;

        while (true)
        {
            displayBoard();

            if (isComplete())
            {
                cout << "\nCongratulations! Sudoku solved.\n";
                break;
            }

            cout << "\nEnter row column number (1-9)";
            cout << "\nEnter 0 0 0 to quit\n";
            cout << "Input: ";

            cin >> row >> col >> num;

            if (row == 0 && col == 0 && num == 0)
            {
                cout << "Game exited.\n";
                break;
            }

            row--;
            col--;

            if (row < 0 || row >= 9 || col < 0 || col >= 9 || num < 1 || num > 9)
            {
                cout << "Invalid input.\n";
                continue;
            }

            if (fixed[row][col])
            {
                cout << "Cannot change fixed cell.\n";
                continue;
            }

            int temp = board[row][col];
            board[row][col] = 0;

            if (isSafe(row, col, num))
            {
                board[row][col] = num;
                cout << "Number placed successfully.\n";
            }
            else
            {
                board[row][col] = temp;
                cout << "Invalid move.\n";
            }
        }
    }
};

int main()
{
    SudokuGame game;
    game.play();

    return 0;
}