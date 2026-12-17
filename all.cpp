#include <iostream>
using namespace std;

// 1. Linear Search
int LinearSearch(int list[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (list[i] == target)
            return i;
    }
    return -1;
}

// 2. Binary Search (sorted array required)
int BinarySearch(int list[], int n, int target) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (list[mid] == target)
            return mid;
        else if (list[mid] < target)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

// 3. Bubble Sort
void BubbleSort(int list[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (list[j] > list[j + 1]) {
                int temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}
    
// 4. Simple Sort
void SimpleSort(int list[], int n) {
    for (int i = 0; i <= n - 2; i++) {
        for (int j = i + 1; j <= n - 1; j++) {
            if (list[i] > list[j]) {
                int temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }
}

int main() {
    int list[] = {5, 3, 8, 1, 2};
    int n = 5;

    // Linear Search
    cout << "Linear Search: "
         << LinearSearch(list, n, 8) << endl;

    // Binary Search needs a sorted array
    int sorted[] = {1, 2, 3, 5, 8};
    cout << "Binary Search: "
         << BinarySearch(sorted, n, 5) << endl;

    // Bubble Sort
    int bubble[] = {5, 3, 8, 1, 2};
    BubbleSort(bubble, n);

    cout << "Bubble Sort: ";
    for (int i = 0; i < n; i++)
        cout << bubble[i] << " ";
    cout << endl;

    // Simple Sort
    int simple[] = {5, 3, 8, 1, 2};
    SimpleSort(simple, n);

    cout << "Simple Sort: ";
    for (int i = 0; i < n; i++)
        cout << simple[i] << " ";
    cout << endl;

    return 0;
}