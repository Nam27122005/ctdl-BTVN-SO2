#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <limits>

using namespace std;

pair<long long, int> max_sliding_window(const vector<long long>& arr, int k) {
    int n = arr.size();
    if (k > n || k <= 0) {
        cout << "Loi: k phai nam trong khoang [1, n]" << endl;
        return {-1, -1};
    }

    long long current_sum = 0;
    for (int i = 0; i < k; ++i) {
        current_sum += arr[i];
    }

    long long max_sum = current_sum;
    int start_idx = 1;

    for (int i = k; i < n; ++i) {
        current_sum += arr[i] - arr[i - k];
        if (current_sum > max_sum) {
            max_sum = current_sum;
            start_idx = i - k + 2; // Đánh số từ 1
        }
    }

    return {max_sum, start_idx};
}

void run_mandatory_tests() {
    cout << "--- TEST BAT BUOC (C++) ---" << endl;
    struct TestCase {
        int n, k;
        vector<long long> arr;
        long long exp_sum;
        int exp_pos;
    };

    vector<TestCase> tests = {
        {9, 4, {1, 4, 2, 10, 2, 3, 1, 0, 20}, 24, 6},
        {4, 2, {-3, -1, -4, -1}, -4, 1},
        {3, 3, {5, 5, 5}, 15, 1}
    };

    for (const auto& t : tests) {
        auto [s, pos] = max_sliding_window(t.arr, t.k);
        if (s == t.exp_sum && pos == t.exp_pos) {
            cout << "DAT: tong " << s << ", bat dau tai vi tri " << pos << endl;
        } else {
            cout << "LOI!" << endl;
        }
    }
}

void timing_benchmark() {
    cout << "\n--- DO THOI GIAN (n = 1.000.000, k = 1.000) ---" << endl;
    int n = 1000000, k = 1000;
    vector<long long> arr(n);
    
    mt19937_64 rng(12345);
    uniform_int_distribution<long long> dist(-1e9, 1e9);
    for (int i = 0; i < n; ++i) arr[i] = dist(rng);

    auto start = chrono::high_resolution_clock::now();
    auto [s, pos] = max_sliding_window(arr, k);
    auto end = chrono::high_resolution_clock::now();

    chrono::duration<double> diff = end - start;
    cout << "Cua so truot O(n): " << diff.count() << "s | Tong: " << s << " tai " << pos << endl;
}

int main() {
    run_mandatory_tests();
    timing_benchmark();
    return 0;
}