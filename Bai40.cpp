#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

void kadaneWithIndices(const vector<long long>& a) {
    if (a.empty()) return;

    long long max_sum = a[0];
    long long cur_sum = a[0];
    int best_start = 0, best_end = 0;
    int cur_start = 0;

    for (size_t i = 1; i < a.size(); ++i) {
        if (cur_sum < 0) {
            cur_sum = a[i];
            cur_start = i;
        } else {
            cur_sum += a[i];
        }

        // Dùng dấu > để giữ lại đoạn xuất hiện sớm nhất
        if (cur_sum > max_sum) {
            max_sum = cur_sum;
            best_start = cur_start;
            best_end = i;
        }
    }

    // Quy đổi từ 0-indexed sang 1-indexed
    cout << "tổng " << max_sum << ", đoạn [" << best_start + 1 << ".." << best_end + 1 << "]\n";
}

int main() {
    SetConsoleOutputCP(CP_UTF8); // Sửa lỗi font tiếng Việt trên Windows

    vector<vector<long long>> test_cases = {
        {4, -3, 5, -2, -1, 2, 6, -9},
        {-5, -2, -9},
        {-2, 1, -3, 4, -1, 2, 1, -5, 4},
        {1, 2, 3, 4}
    };

    for (const auto& test : test_cases) {
        kadaneWithIndices(test);
    }

    return 0;
}