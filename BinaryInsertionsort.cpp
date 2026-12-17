
#include <iostream>
using namespace std;

int main() {
    int arr[] = {40, 10, 50, 20, 30};
    int n = 5;

    for (int i = 1; i < n; i++) {

        int key = arr[i];

        int low = 0;
        int high = i - 1;

        while (low <= high) {
            int mid = (low + high) / 2;

            if (arr[mid] > key)
                high = mid - 1;
            else
                low = mid + 1;
        }

        // Shift elements to the right
        for (int j = i; j > low; j--) {
            arr[j] = arr[j - 1];
        }

        arr[low] = key;
    }

    // Display sorted array
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
