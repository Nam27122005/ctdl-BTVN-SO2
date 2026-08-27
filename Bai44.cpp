#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <random>
#include <iomanip>
#include <windows.h>

using namespace std;

// Thuật toán Selection Sort O(n^2)
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(arr[i], arr[min_idx]);
    }
}

double measureTime(int n, int runs = 3) {
    double best_time = 1e9;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 10000);

    for (int r = 0; r < runs; ++r) {
        vector<int> arr(n);
        for (int i = 0; i < n; ++i) arr[i] = dis(gen);

        auto start = chrono::steady_clock::now();
        selectionSort(arr);
        auto end = chrono::steady_clock::now();

        double elapsed = chrono::duration<double>(end - start).count();
        best_time = min(best_time, elapsed); // Lấy thời gian nhỏ nhất
    }
    return best_time;
}

int main() {
    SetConsoleOutputCP(CP_UTF8); // Chống lỗi font tiếng Việt

    vector<int> sizes = {500, 1000, 2000, 4000};
    vector<double> times;

    cout << left << setw(8) << "n" 
         << setw(22) << "Thời gian T(n) (s)" 
         << setw(20) << "Tỉ lệ T(2n)/T(n)" << "\n";
    cout << string(50, '-') << "\n";

    for (size_t i = 0; i < sizes.size(); ++i) {
        double t = measureTime(sizes[i]);
        times.push_back(t);

        if (i == 0) {
            cout << left << setw(8) << sizes[i] 
                 << setw(22) << fixed << setprecision(6) << t 
                 << setw(20) << "-" << "\n";
        } else {
            double ratio = times[i] / times[i - 1];
            cout << left << setw(8) << sizes[i] 
                 << setw(22) << fixed << setprecision(6) << t 
                 << setw(20) << fixed << setprecision(2) << ratio << "\n";
        }
    }
    return 0;
}