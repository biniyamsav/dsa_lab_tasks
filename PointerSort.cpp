#include <iostream>
using namespace std;

int main() {
    int arr[] = {40, 10, 50, 20, 30};
    int n = 5;

    int* ptr [10];
    for(int i=0;i<n;i++)
         ptr[i]=&arr[i];

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) 
        {

            if (*ptr[j] > *ptr[j + 1]) 
            {
                int *temp = ptr[j];
                ptr[j] = ptr[j + 1];
                ptr[j + 1] = temp;
            }
        }
    }
 cout<<"Original array"<<endl;
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
cout<<endl;
    cout<<"Sorted array"<<endl;
    for (int i = 0; i < n; i++) {
        cout << *ptr[i] << " ";
    }

    return 0;
}