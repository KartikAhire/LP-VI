#include <iostream>
#include <vector>
#include <omp.h>
#include <climits>

using namespace std;

int main() {

    int n;
    int sum = 0;

    int minimum = INT_MAX;
    int maximum = INT_MIN;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Parallel Reduction
    #pragma omp parallel for reduction(+:sum) reduction(min:minimum) reduction(max:maximum)
    for (int i = 0; i < n; i++) {

        sum += arr[i];

        if (arr[i] < minimum)
            minimum = arr[i];

        if (arr[i] > maximum)
            maximum = arr[i];
    }

    double average = (double)sum / n;

    cout << "\nMinimum Value: " << minimum << endl;
    cout << "Maximum Value: " << maximum << endl;
    cout << "Sum: " << sum << endl;
    cout << "Average: " << average << endl;

    return 0;
}