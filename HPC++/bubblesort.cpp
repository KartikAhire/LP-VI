#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

// Sequential Bubble Sort
void seqSort(vector<int>& a, int n) {

    for (int i = 0; i < n - 1; i++)

        for (int j = 0; j < n - i - 1; j++)

            if (a[j] > a[j + 1])

                swap(a[j], a[j + 1]);
}

// Parallel Bubble Sort
void parSort(vector<int>& a, int n) {

    for (int i = 0; i < n; i++) {

        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2)

            if (a[j] > a[j + 1])

                swap(a[j], a[j + 1]);

        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2)

            if (a[j] > a[j + 1])

                swap(a[j], a[j + 1]);
    }
}

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> a1(n), a2(n);

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++) {

        cin >> a1[i];
        a2[i] = a1[i];
    }

    // Sequential Time
    double start1 = omp_get_wtime();

    seqSort(a1, n);

    double end1 = omp_get_wtime();

    // Parallel Time
    double start2 = omp_get_wtime();

    parSort(a2, n);

    double end2 = omp_get_wtime();

    cout << "\nSequential Bubble Sort:\n";

    for (int x : a1)
        cout << x << " ";

    cout << "\nTime: " << end1 - start1 << " seconds\n";

    cout << "\nParallel Bubble Sort:\n";

    for (int x : a2)
        cout << x << " ";

    cout << "\nTime: " << end2 - start2 << " seconds\n";

    return 0;
}