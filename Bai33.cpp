#include <iostream>

using namespace std;

void countAndSum(long long n) {
    long long temp = n;
    int count = 0;
    long long sum = 0;
    
    // Tách từng chữ số bằng phép chia 10 và chia lấy dư
    while (temp > 0) {
        sum += temp % 10;
        temp /= 10;
        count++;
    }
    
    cout << count << " " << sum << "\n";
}

int main() {
    // Mảng test case tự động chạy
    long long test_cases[] = {
        7, 
        100, 
        987654321, 
        1000000000LL, 
        1000000000000000000LL
    };
    
    for (long long n : test_cases) {
        cout << n << " -> ";
        countAndSum(n);
    }
    
    return 0;
}