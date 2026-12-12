#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ==========================================
// 1. BUBBLE SORT
// ==========================================

void bubbleSort(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n - 1; i++)
    {
        bool isSwap = false;

        // REVISE: Always start j from 0.
        for (int j = 0; j < n - i - 1; j++)
        {
            // REVISE: Compare and swap adjacent elements.
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
                isSwap = true;
            }
        }

        if (!isSwap)
        {
            break;
        }
    }
}

// ==========================================
// 2. SELECTION SORT
// ==========================================

void selectionSort(vector<int> &arr)
{
    int n = arr.size();

    for (int i = 0; i < n - 1; i++)
    {
        // REVISE: Store minimum index, not minimum value.
        int minimum = i;

        for (int j = i + 1; j < n; j++)
        {
            if (arr[j] < arr[minimum])
            {
                minimum = j;
            }
        }

        // REVISE: Swap two array elements.
        if (i != minimum)
        {
            swap(arr[i], arr[minimum]);
        }
    }
}

// ==========================================
// 3. INSERTION SORT
// ==========================================

void insertionSort(vector<int> &arr)
{
    int n = arr.size();
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// ==========================================
// 4. SHELL SORT
// ==========================================

void shellSort(vector<int> &arr)
{
    int n = arr.size();

    // REVISE: Reduce gap only after completing a pass.
    for (int gap = n / 2; gap > 0; gap /= 2)
    {
        // REVISE: Increment i by 1, not gap.
        for (int i = gap; i < n; i++)
        {
            int key = arr[i];
            int j = i - gap;

            while (j >= 0 && arr[j] > key)
            {
                arr[j + gap] = arr[j];
                j -= gap;
            }

            arr[j + gap] = key;
        }
    }
}

// ==========================================
// 5. MERGE SORT
// ==========================================

void merge(vector<int> &arr, int low, int mid, int high)
{
    int i = low;
    int j = mid + 1;
    int k = low;

    // REVISE: Avoid fixed-size temporary storage.
    vector<int> temp(arr.size());

    while (i <= mid && j <= high)
    {
        if (arr[i] <= arr[j])
        {
            temp[k++] = arr[i++];
        }
        else
        {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid)
    {
        temp[k++] = arr[i++];
    }

    while (j <= high)
    {
        temp[k++] = arr[j++];
    }

    // REVISE: high is inclusive, use <= instead of <.
    for (i = low; i <= high; i++)
    {
        arr[i] = temp[i];
    }
}

void mergeSort(vector<int> &arr, int low, int high)
{
    // REVISE: condition
    if (low >= high)
    {
        return;
    }

    int mid = low + (high - low) / 2;

    mergeSort(arr, low, mid);
    mergeSort(arr, mid + 1, high);

    merge(arr, low, mid, high);
}

// ==========================================
// 6. QUICK SORT
// ==========================================

int partition(vector<int> &arr, int low, int high)
{
    int pivot = arr[low];
    int i = low;
    int j = high;

    while (i < j)
    {
        while (i <= high && arr[i] <= pivot)
        {
            i++;
        }

        while (j >= low && arr[j] > pivot)
        {
            j--;
        }

        if (i < j)
        {
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[j], arr[low]);

    // REVISE: return pivot index
    return j;
}

void quickSort(vector<int> &arr, int low, int high)
{
    if (low >= high)
    {
        return;
    }

    int pivotIndex = partition(arr, low, high);

    // REVISE: Exclude pivot from both recursive calls.
    quickSort(arr, low, pivotIndex - 1);
    quickSort(arr, pivotIndex + 1, high);
}

// ==========================================
// 7. RADIX SORT
// ==========================================

int getMax(const vector<int> &arr)
{
    int maximum = arr[0];

    for (int i = 1; i < arr.size(); i++)
    {
        if (arr[i] > maximum)
            maximum = arr[i];
    }

    return maximum;
}

void radixSort(vector<int> &arr)
{
    int maximum = getMax(arr);

    // REVISE: Use long long to prevent overflow.
    for (long long places = 1; maximum / places > 0; places *= 10)
    {
        // REVISE: Initialize 10 empty buckets.
        vector<vector<int>> buckets(10);

        for (int i = 0; i < arr.size(); i++)
        {
            int digit = (arr[i] / places) % 10;
            buckets[digit].push_back(arr[i]);
        }

        int index = 0;

        for (int i = 0; i < 10; i++)
        {
            for (int value : buckets[i])
            {
                arr[index++] = value;
            }
        }
    }
}

// ==========================================
// DISPLAY AND INPUT
// ==========================================

void displayArray(const vector<int> &arr)
{
    for (int value : arr)
    {
        cout << value << " ";
    }

    cout << endl;
}

bool inputArray(vector<int> &arr)
{
    int size;

    cout << "Enter size of array: ";

    if (!(cin >> size) || size < 1)
    {
        cout << "Invalid size" << endl;
        return false;
    }

    arr.resize(size);

    cout << "Enter " << size << " elements: ";

    for (int i = 0; i < size; i++)
    {
        if (!(cin >> arr[i]))
        {
            cout << "Invalid element" << endl;
            return false;
        }
    }

    return true;
}

// ==========================================
// MAIN PROGRAM
// ==========================================

int main()
{
    int choice;
    vector<int> arr;

    do
    {
        cout << "\n===== SORTING MENU =====\n";
        cout << "1. Bubble Sort\n";
        cout << "2. Selection Sort\n";
        cout << "3. Insertion Sort\n";
        cout << "4. Shell Sort\n";
        cout << "5. Merge Sort\n";
        cout << "6. Quick Sort\n";
        cout << "7. Radix Sort\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";

        if (!(cin >> choice))
            return 0;

        if (choice == 0)
            break;

        if (choice < 1 || choice > 7)
        {
            cout << "Invalid choice" << endl;
            continue;
        }

        if (!inputArray(arr))
        {
            if (cin.eof())
                return 0;

            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        // Radix sort supports non-negative integers only.
        if (choice == 7)
        {
            bool valid = true;

            for (int value : arr)
            {
                if (value < 0)
                {
                    valid = false;
                    break;
                }
            }

            if (!valid)
            {
                cout << "Radix sort requires non-negative integers"
                     << endl;
                continue;
            }
        }

        cout << "Before sorting: ";
        displayArray(arr);

        switch (choice)
        {
        case 1:
            bubbleSort(arr);
            break;

        case 2:
            selectionSort(arr);
            break;

        case 3:
            insertionSort(arr);
            break;

        case 4:
            shellSort(arr);
            break;

        case 5:
            mergeSort(arr, 0, (int)arr.size() - 1);
            break;

        case 6:
            quickSort(arr, 0, (int)arr.size() - 1);
            break;

        case 7:
            radixSort(arr);
            break;
        }

        cout << "After sorting: ";
        displayArray(arr);

    } while (choice != 0);

    return 0;
}