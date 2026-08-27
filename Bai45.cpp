#include <iostream>
#include <vector>

using namespace std;

/*
  NHAN XET BAT BUOC:
  1. Bay tran so: Voi m <= 10^9, tich (m-1)^2 < 10^18 van vua kieu long long. 
     Neu m > 3*10^9, tich vuot 9*10^18, C++ bat buoc phai dung __int128.
  2. Ung dung: Dung trong thuat toan ma hoa RSA va Ham bam da thuc (Polynomial Hash).
*/

// Ham tinh (a^b) % m voi do phuc tap O(log b)
long long powerMod(long long a, long long b, long long m) {
    long long res = 1 % m; // Khoi tao 1 % m de dung voi test m = 1
    a %= m;
    
    while (b > 0) {
        if (b & 1) { // Neu bit cuoi la 1
            res = (res * a) % m;
        }
        a = (a * a) % m;
        b >>= 1; // b = b / 2
    }
    return res;
}

struct TestCase {
    long long a, b, m;
};

int main() {
    vector<TestCase> tests = {
        {2, 10, 1000},
        {3, 1000000000000000000LL, 1000000007},
        {2, 1000000000000000000LL, 1000000007},
        {123456789, 987654321, 1000000007},
        {5, 0, 7},
        {7, 1, 1}
    };

    for (const auto& t : tests) {
        long long ans = powerMod(t.a, t.b, t.m);
        cout << "a=" << t.a << ", b=" << t.b << ", m=" << t.m 
             << " => ModPow: " << ans << "\n";
    }
    return 0;
}