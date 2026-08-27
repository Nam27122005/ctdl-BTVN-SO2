#include <iostream>
#include <vector>
#include <windows.h>

using namespace std;

// 1. Cách đệ quy thuần (O(1.618^n))
long long fib_recursive(int n, long long& calls) {
    calls++;
    if (n == 1 || n == 2) return 1;
    return fib_recursive(n - 1, calls) + fib_recursive(n - 2, calls);
}

// 2. Cách ghi nhớ (Memoization - O(n))
long long fib_memo_helper(int n, vector<long long>& memo) {
    if (n == 1 || n == 2) return 1;
    if (memo[n] != 0) return memo[n]; // Trả về nếu đã tính
    memo[n] = fib_memo_helper(n - 1, memo) + fib_memo_helper(n - 2, memo);
    return memo[n];
}

long long fib_memo(int n) {
    vector<long long> memo(n + 1, 0);
    return fib_memo_helper(n, memo);
}

// 3. Cách lặp (Khử đệ quy - O(n) thời gian, O(1) bộ nhớ)
long long fib_iterative(int n) {
    if (n == 1 || n == 2) return 1;
    long long prev2 = 1, prev1 = 1, curr;
    for (int i = 3; i <= n; i++) {
        curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return curr;
}

void solve(int n) {
    cout << "Test n = " << n << ":\n";
    
    // Xử lý báo lỗi tràn long long
    if (n > 92) {
        cout << "  -> Lỗi: Tràn kiểu long long! (n > 92)\n\n";
        return;
    }

    // In kết quả từ cách lặp và ghi nhớ
    cout << "  -> F = " << fib_iterative(n) << " (Cách Lặp / Ghi nhớ)\n";

    // Chỉ chạy đệ quy thuần nếu n đủ nhỏ để tránh treo máy
    if (n <= 35) {
        long long calls = 0;
        fib_recursive(n, calls);
        cout << "  -> Số lời gọi (Đệ quy): " << calls << "\n\n";
    } else {
        cout << "  -> (Bỏ qua chạy đệ quy thuần vì n quá lớn)\n\n";
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8); // Sửa lỗi font tiếng Việt

    int test_cases[] = {10, 20, 30, 92, 93};
    for (int n : test_cases) {
        solve(n);
    }
    return 0;
}