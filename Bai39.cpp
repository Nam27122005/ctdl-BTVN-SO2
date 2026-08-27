#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

// 1. CÁC THUẬT TOÁN
int max_subarray_n3(const vector<int>& arr) {
    int n = arr.size();
    int best = arr[0];
    for (int i = 0; i < n; ++i) {
        for (int j = i; j < n; ++j) {
            int current_sum = 0;
            for (int k = i; k <= j; ++k) current_sum += arr[k];
            best = max(best, current_sum);
        }
    }
    return best;
}

int max_subarray_n2(const vector<int>& arr) {
    int n = arr.size();
    int best = arr[0];
    for (int i = 0; i < n; ++i) {
        int current_sum = 0;
        for (int j = i; j < n; ++j) {
            current_sum += arr[j];
            best = max(best, current_sum);
        }
    }
    return best;
}

int max_subarray_kadane(const vector<int>& arr) {
    int n = arr.size();
    int best = arr[0];
    int current_max = arr[0];
    for (int i = 1; i < n; ++i) {
        current_max = max(arr[i], current_max + arr[i]);
        best = max(best, current_max);
    }
    return best;
}

// 2. KIỂM THỬ BẮT BUỘC
void run_mandatory_tests() {
    cout << "--- TEST BAT BUOC (C++) ---" << endl;
    struct TestCase { vector<int> arr; int expected; };
    vector<TestCase> tests = {
        {{4, -3, 5, -2, -1, 2, 6, -9}, 11},
        {{-5, -2, -9}, -2},
        {{1, 2, 3, 4}, 10},
        {{-2, 1, -3, 4, -1, 2, 1, -5, 4}, 6},
        {{0, -1, 0}, 0}
    };

    for (const auto& t : tests) {
        int r1 = max_subarray_n3(t.arr);
        int r2 = max_subarray_n2(t.arr);
        int r3 = max_subarray_kadane(t.arr);
        if (r1 == t.expected && r2 == t.expected && r3 == t.expected) {
            cout << "DAT | Ky vong: " << t.expected << endl;
        } else {
            cout << "LOI | Ky vong: " << t.expected << endl;
        }
    }
}

// 3. KIỂM THỬ TỰ ĐỘNG
void auto_test() {
    cout << "\n--- KIEM THU TU DONG 1000 TESTS (C++) ---" << endl;
    mt19937 rng(12345);
    uniform_int_distribution<int> dist_n(1, 50);
    uniform_int_distribution<int> dist_val(-50, 50);

    for (int t = 0; t < 1000; ++t) {
        int n = dist_n(rng);
        vector<int> arr(n);
        for (int i = 0; i < n; ++i) arr[i] = dist_val(rng);

        int a1 = max_subarray_n3(arr);
        int a2 = max_subarray_n2(arr);
        int a3 = max_subarray_kadane(arr);

        if (a1 != a2 || a2 != a3) {
            cout << "LECH KET QUA!" << endl;
            return;
        }
    }
    cout << "OK - Toan bo 1000 mang ngau nhien deu khop!" << endl;
}

// 4. ĐO THỜI GIAN VÀ TỈ LỆ
void timing_test() {
    cout << "\n--- BANG THOI GIAN VA TI LE T(2n)/T(n) (C++) ---" << endl;
    vector<int> ns = {200, 400, 800};
    vector<double> t_n3, t_n2, t_n1;
    mt19937 rng(54321);
    uniform_int_distribution<int> dist_val(-50, 50);

    for (int n : ns) {
        vector<int> arr(n);
        for (int i = 0; i < n; ++i) arr[i] = dist_val(rng);

        auto start = chrono::high_resolution_clock::now();
        max_subarray_n3(arr);
        auto end = chrono::high_resolution_clock::now();
        t_n3.push_back(chrono::duration<double>(end - start).count());

        start = chrono::high_resolution_clock::now();
        max_subarray_n2(arr);
        end = chrono::high_resolution_clock::now();
        t_n2.push_back(chrono::duration<double>(end - start).count());

        start = chrono::high_resolution_clock::now();
        max_subarray_kadane(arr);
        end = chrono::high_resolution_clock::now();
        t_n1.push_back(chrono::duration<double>(end - start).count());

        cout << "n = " << setw(3) << n 
             << " | O(n^3): " << fixed << setprecision(6) << t_n3.back() << "s"
             << " | O(n^2): " << t_n2.back() << "s"
             << " | O(n): " << t_n1.back() << "s" << endl;
    }

    cout << "\nSo sanh ti le T(2n)/T(n):" << endl;
    cout << "O(n^3) (Du doan ~8x): 200->400: " << t_n3[1]/t_n3[0] << "x | 400->800: " << t_n3[2]/t_n3[1] << "x" << endl;
    cout << "O(n^2) (Du doan ~4x): 200->400: " << t_n2[1]/t_n2[0] << "x | 400->800: " << t_n2[2]/t_n2[1] << "x" << endl;
    cout << "O(n)   (Du doan ~2x): 200->400: " << t_n1[1]/t_n1[0] << "x | 400->800: " << t_n1[2]/t_n1[1] << "x" << endl;
}

int main() {
    run_mandatory_tests();
    auto_test();
    timing_test();
    return 0;
}