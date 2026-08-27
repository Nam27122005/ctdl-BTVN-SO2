#include <iostream>

using namespace std;

void checkPerfectSquare(long long n) {
    if (n < 0) {
        cout << n << " -> NO\n";
        return;
    }
    
    long long left = 0;
    long long right = 1000000000; 
    
    while (left <= right) {
        long long mid = left + (right - left) / 2;
        long long sq = mid * mid;
        
        if (sq == n) {
            cout << n << " -> YES\n";
            return;
        } else if (sq < n) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    cout << n << " -> NO\n";
}

int main() {
    // Mảng chứa các số tự động test (không cần gõ tay)
    long long test_cases[] = {0, 1, 2, 15, 16, 144, 2147395600, 999999999999, 1000000000000};
    
    // Duyệt qua từng số trong mảng và kiểm tra
    for (long long n : test_cases) {
        checkPerfectSquare(n);
    }
    
    return 0;
}
