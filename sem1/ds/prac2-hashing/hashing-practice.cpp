#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
using namespace std;

int hashTable[100];
int tableSize;
int collisions = 0;

// ==========================================
// BASIC OPERATIONS
// ==========================================

void initialiseHashTable()
{
    for (int i = 0; i < tableSize; i++)
        hashTable[i] = -1;

    collisions = 0;
}

void displayHashTable()
{
    cout << "\nIndex\tValue\n";

    for (int i = 0; i < tableSize; i++)
    {
        cout << i << "\t";

        if (hashTable[i] == -1)
            cout << "Empty";
        else
            cout << hashTable[i];

        cout << endl;
    }

    cout << "Total collisions: " << collisions << endl;
}

// ==========================================
// COLLISION RESOLUTION
// ==========================================

int linearProbe(int index)
{
    int start = index;

    // REVISE: Check the stored value, not the index.
    while (hashTable[index] != -1)
    {
        index = (index + 1) % tableSize;
        collisions++;

        if (index == start)
            return -1;
    }

    return index;
}

void insertKey(int key, long long index)
{
    if (index < 0)
    {
        cout << "Invalid hash index" << endl;
        return;
    }

    index = index % tableSize;

    cout << "Calculated hash index: " << index << endl;

    int position = linearProbe(index);

    if (position == -1)
    {
        cout << "Hash table is full" << endl;
        return;
    }

    hashTable[position] = key;

    cout << key << " inserted at index "
         << position << endl;
}

// ==========================================
// HELPER FUNCTIONS
// ==========================================

int countDigits(long long number)
{
    // REVISE: Zero contains one digit.
    if (number == 0)
        return 1;

    int count = 0;

    while (number != 0)
    {
        count++;
        number /= 10;
    }

    return count;
}

int getDigitAtPosition(long long number, int position)
{
    // REVISE: Validate position before removing digits.
    if (position < 1 || position > countDigits(number))
    {
        cout << "Invalid Position" << endl;
        return -1;
    }

    // REVISE: Remove position - 1 digits, not position digits.
    while (position > 1)
    {
        number /= 10;
        position--;
    }

    return number % 10;
}

int getK()
{
    return countDigits(tableSize - 1);
}

int powerOf10(int k)
{
    int result = 1;

    for (int i = 0; i < k; i++)
        result *= 10;

    return result;
}

int reverseDigits(int number, int k)
{
    int result = 0, digit = 0;

    while (k > 0)
    {
        digit = number % 10;
        result = result * 10 + digit;
        number /= 10;
        k--;
    }

    return result;
}

// ==========================================
// 1. MODULO DIVISION HASHING
// ==========================================

int moduloDivisionHash(int key)
{
    // REVISE: Only calculate the hash index.
    return key % tableSize;
}

// ==========================================
// 2. DIRECT HASHING
// ==========================================

int directHash(int key)
{
    // REVISE: Direct hashing does not use modulo.
    if (key < 0 || key >= tableSize)
        return -1;

    return key;
}

// ==========================================
// 3. DIGIT EXTRACTION HASHING
// ==========================================

long long digitExtractionHash(int key, vector<int> &positions)
{
    sort(positions.begin(), positions.end(), greater<int>());

    long long result = 0;

    for (int i = 0; i < positions.size(); i++)
    {
        // REVISE: Pass both key and digit position.
        int digit = getDigitAtPosition(key, positions[i]);

        // REVISE: Skip invalid positions.
        if (digit == -1)
            continue;

        result = result * 10 + digit;
    }

    return result;
}

// ==========================================
// 4. MID SQUARE HASHING
// ==========================================

int midSquareHash(int key)
{
    long long square = 1LL * key * key;

    int digitCount = countDigits(square);
    int result = 0;

    if (digitCount % 2 != 0)
    {
        // REVISE: Pass square as the first argument.
        result = getDigitAtPosition(square, digitCount / 2 + 1);
    }
    else
    {
        // REVISE: Extract the higher position first.
        result = getDigitAtPosition(square, digitCount / 2 + 1);

        result = result * 10 +
                 getDigitAtPosition(square, digitCount / 2);
    }

    return result;
}

// ==========================================
// 5. FOLDING HASHING
// ==========================================

int foldingHash(int key)
{
    int k = getK();
    int divisor = powerOf10(k);
    int sum = 0;

    while (key != 0)
    {
        sum += key % divisor;
        key /= divisor;
    }

    return sum % divisor;
}

// ==========================================
// 6. FOLD BOUNDARY HASHING
// ==========================================

int foldBoundaryHash(int key)
{
    int k = getK();
    int divisor = powerOf10(k);

    vector<int> groups;
    int sum = 0;

    while (key != 0)
    {
        groups.push_back(key % divisor);
        key /= divisor;
    }

    if (groups.size() > 1)
    {
        // REVISE: Reverse exactly k digits, not countDigits().
        groups[0] = reverseDigits(groups[0], k);

        groups[groups.size() - 1] =
            reverseDigits(groups[groups.size() - 1], k);
    }

    // REVISE: Start summation from index 0, not 1.
    for (int i = 0; i < groups.size(); i++)
        sum += groups[i];

    return sum % divisor;
}

// ==========================================
// MAIN PROGRAM
// ==========================================

int main()
{
    int choice, option, key;

    cout << "Enter hash table size (1-100): ";

    if (!(cin >> tableSize) || tableSize < 1 || tableSize > 100)
    {
        cout << "Invalid table size" << endl;
        return 0;
    }

    do
    {
        cout << "\n===== HASHING MENU =====\n";
        cout << "1. Modulo Division\n";
        cout << "2. Direct Hashing\n";
        cout << "3. Digit Extraction\n";
        cout << "4. Mid Square\n";
        cout << "5. Folding\n";
        cout << "6. Fold Boundary\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";

        if (!(cin >> choice))
            return 0;

        if (choice == 0)
            break;

        if (choice < 1 || choice > 6)
        {
            cout << "Invalid choice" << endl;
            continue;
        }

        initialiseHashTable();

        vector<int> positions;

        // Input digit positions only for digit extraction.
        if (choice == 3)
        {
            int n, position;

            cout << "Enter number of digits to extract: ";

            if (!(cin >> n))
                return 0;

            if (n < 1 || n > 10)
            {
                cout << "Invalid number of digits" << endl;
                continue;
            }

            cout << "Enter positions from right (1 = units): ";

            bool valid = true;

            for (int i = 0; i < n; i++)
            {
                if (!(cin >> position))
                    return 0;

                if (position < 1 || position > 10)
                    valid = false;

                positions.push_back(position);
            }

            if (!valid)
            {
                cout << "Invalid positions" << endl;
                continue;
            }
        }

        // Common submenu for all hashing techniques.
        do
        {
            cout << "\n1. Insert Key\n";
            cout << "2. Display Hash Table\n";
            cout << "0. Back\n";

            cout << "Enter option: ";

            if (!(cin >> option))
                return 0;

            if (option == 1)
            {
                cout << "Enter key: ";

                if (!(cin >> key))
                    return 0;

                if (key < 0)
                {
                    cout << "Enter a non-negative key" << endl;
                    continue;
                }

                long long index = -1;

                switch (choice)
                {
                case 1:
                    index = moduloDivisionHash(key);
                    break;

                case 2:
                    index = directHash(key);
                    break;

                case 3:
                    index = digitExtractionHash(key, positions);
                    break;

                case 4:
                    index = midSquareHash(key);
                    break;

                case 5:
                    index = foldingHash(key);
                    break;

                case 6:
                    index = foldBoundaryHash(key);
                    break;
                }

                insertKey(key, index);
            }
            else if (option == 2)
            {
                displayHashTable();
            }
            else if (option != 0)
            {
                cout << "Invalid option" << endl;
            }

        } while (option != 0);

    } while (choice != 0);

    return 0;
}