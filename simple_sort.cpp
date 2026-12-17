#include <iostream>
using namespace std;

void SimpleSort(int list[], int n)
{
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

int main()
{
    int list[] = {5, 3, 8, 1, 2};
    int n = 5;

    SimpleSort(list, n);

    for (int i = 0; i < n; i++)
        cout << list[i] << " ";

    return 0;
}