#include <iostream>
#include <vector>

using namespace std;

// Hàm xử lý đảo ngược số
long long reverseNum(long long n) {
    long long sign = (n < 0) ? -1 : 1;
    long long temp = (n < 0) ? -n : n;
    long long rev = 0;
    while (temp > 0) {
        rev = rev * 10 + temp % 10;
        temp /= 10;
    }
    return sign * rev;
}

int main() {
    // Danh sách các test case theo đề bài
    vector<long long> tests = {12345, 1000, 7, -123, 2147483647};

    for (long long n : tests) {
        cout << "Input: " << n << " => Result: " << reverseNum(n) << endl;
    }
    return 0;
}