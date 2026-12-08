#include <iostream>
#include <vector>
#include <utility>

using namespace std;

bool validateMatrix(const vector<vector<int>> &matrix)
{
    if (matrix.size() < 1 || matrix[0].size() < 1)
    {
        return false;
    }
    for (int i = 1; i < matrix.size(); i++)
    {
        if (matrix[i].size() != matrix[i - 1].size())
        {
            return false;
        }
    }
    return true;
}

pair<int, int> getDimensions(
    const vector<vector<int>> &matrix)
{
    if (!validateMatrix(matrix))
    {
        return {-1, -1};
    }
    return {matrix.size(), matrix[0].size()};
}

vector<vector<int>> addMatrices(
    const vector<vector<int>> &a,
    const vector<vector<int>> &b)
{
    if (!validateMatrix(a) || !validateMatrix(b))
    {
        return {};
    }
    if (getDimensions(a) != getDimensions(b))
    {
        return {};
    }
    vector<vector<int>> c(a.size(), vector<int>(a[0].size(), 0));
    for (int i = 0; i < a.size(); i++)
    {
        for (int j = 0; j < a[i].size(); j++)
        {
            c[i][j] = a[i][j] + b[i][j];
        }
    }
    return c;
}

vector<vector<int>> multiplyMatrices(
    const vector<vector<int>> &a,
    const vector<vector<int>> &b)
{
    if (!validateMatrix(a) || !validateMatrix(b))
    {
        return {};
    }
    if (getDimensions(a).second != getDimensions(b).first)
    {
        return {};
    }
    vector<vector<int>> c(a.size(), vector<int>(b[0].size(), 0));
    for (int i = 0; i < a.size(); i++)
    {
        for (int j = 0; j < b[0].size(); j++)
        {
            for (int k = 0; k < a[0].size(); k++)
            {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return c;
}

vector<vector<int>> transposeMatrix(
    const vector<vector<int>> &matrix)
{
    if (!validateMatrix(matrix))
    {
        return {};
    }
    vector<vector<int>> transpose(matrix[0].size(), vector<int>(matrix.size(), 0));
    for (int i = 0; i < matrix.size(); i++)
    {
        for (int j = 0; j < matrix[0].size(); j++)
        {
            transpose[j][i] = matrix[i][j];
        }
    }
    return transpose;
}

vector<vector<int>> inputMatrix(int rows, int cols)
{
    if (rows <= 0 || cols <= 0)
    {
        return {};
    }
    vector<vector<int>> matrix(rows, vector<int>(cols));
    cout << "Enter matrix elements:\n";
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (!(cin >> matrix[i][j]))
            {
                return {};
            }
        }
    }
    return matrix;
}

void printMatrix(const vector<vector<int>> &matrix)
{
    if (!validateMatrix(matrix))
    {
        cout << "Invalid matrix or incompatible dimensions.\n";
        return;
    }

    cout << "Result:\n";

    for (int i = 0; i < matrix.size(); i++)
    {
        for (int j = 0; j < matrix[i].size(); j++)
        {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

int main()
{
    int choice, rows, cols;
    vector<vector<int>> a, b, result;

    cout << "===== MATRIX OPERATIONS =====\n";
    cout << "1. Matrix Addition\n";
    cout << "2. Matrix Multiplication\n";
    cout << "3. Matrix Transpose\n";
    cout << "4. Exit\n";

    cout << "Enter your choice: ";

    if (!(cin >> choice))
    {
        cout << "Invalid input.\n";
        return 0;
    }

    if (choice == 4)
    {
        return 0;
    }

    if (choice < 1 || choice > 4)
    {
        cout << "Invalid choice.\n";
        return 0;
    }

    cout << "Enter dimensions of Matrix A: ";

    if (!(cin >> rows >> cols))
    {
        cout << "Invalid dimensions.\n";
        return 0;
    }

    a = inputMatrix(rows, cols);

    if (!validateMatrix(a))
    {
        cout << "Invalid Matrix A.\n";
        return 0;
    }

    if (choice == 1 || choice == 2)
    {
        cout << "Enter dimensions of Matrix B: ";

        if (!(cin >> rows >> cols))
        {
            cout << "Invalid dimensions.\n";
            return 0;
        }

        b = inputMatrix(rows, cols);

        if (!validateMatrix(b))
        {
            cout << "Invalid Matrix B.\n";
            return 0;
        }
    }

    switch (choice)
    {
    case 1:
        result = addMatrices(a, b);
        break;

    case 2:
        result = multiplyMatrices(a, b);
        break;

    case 3:
        result = transposeMatrix(a);
        break;
    }

    printMatrix(result);

    return 0;
}