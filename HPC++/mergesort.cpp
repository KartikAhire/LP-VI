#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

void merge(vector<int>& a, int l, int m, int r) {

    vector<int> temp;
    int i = l, j = m + 1;

    while (i <= m && j <= r) {

        if (a[i] < a[j])
            temp.push_back(a[i++]);

        else
            temp.push_back(a[j++]);
    }

    while (i <= m)
        temp.push_back(a[i++]);

    while (j <= r)
        temp.push_back(a[j++]);

    for (int k = l; k <= r; k++)
        a[k] = temp[k - l];
}

// Sequential Merge Sort
void seqMerge(vector<int>& a, int l, int r) {

    if (l < r) {

        int m = (l + r) / 2;

        seqMerge(a, l, m);
        seqMerge(a, m + 1, r);

        merge(a, l, m, r);
    }
}

// Parallel Merge Sort
void parMerge(vector<int>& a, int l, int r) {

    if (l < r) {

        int m = (l + r) / 2;

        #pragma omp parallel sections
        {
            #pragma omp section
            parMerge(a, l, m);

            #pragma omp section
            parMerge(a, m + 1, r);
        }

        merge(a, l, m, r);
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

    double t1 = omp_get_wtime();

    seqMerge(a1, 0, n - 1);

    double t2 = omp_get_wtime();

    parMerge(a2, 0, n - 1);

    double t3 = omp_get_wtime();

    cout << "\nSequential Merge Sort:\n";

    for (int x : a1)
        cout << x << " ";

    cout << "\nTime: " << t2 - t1 << " sec\n";

    cout << "\nParallel Merge Sort:\n";

    for (int x : a2)
        cout << x << " ";

    cout << "\nTime: " << t3 - t2 << " sec\n";

    return 0;
}