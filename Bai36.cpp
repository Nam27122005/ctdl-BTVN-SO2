#include <iostream>
#include <vector>
#include <string>

using namespace std;

// Hàm nhân chuỗi tự chế để in ra giá trị thật của n! khi bị tràn (thay thế BigInt)
string multiplyStr(string a, int b) {
    int carry = 0;
    string res = "";
    for (int i = a.length() - 1; i >= 0; i--) {
        long long prod = (a[i] - '0') * 1LL * b + carry;
        res = char((prod % 10) + '0') + res; // Dùng char() thay vì to_string để tránh lỗi trình biên dịch
        carry = prod / 10;
    }
    while (carry > 0) {
        res = char((carry % 10) + '0') + res;
        carry /= 10;
    }
    return res;
}

void solve(int n) {
    long long LLONG_MAX_VAL = 9223372036854775807LL; // Giới hạn lớn nhất của long long
    long long f = 1;
    
    for (int i = 1; i <= n; i++) {
        // Kiểm tra tràn số TRƯỚC KHI thực hiện phép nhân
        if (f > LLONG_MAX_VAL / i) {
            // Nếu tràn, dùng hàm nhân chuỗi để tính ra con số khổng lồ thực sự
            string exact_val = "1";
            for(int j = 1; j <= n; j++) exact_val = multiplyStr(exact_val, j);
            
            cout << "TRAN SO (" << n << "! = " << exact_val << " > " << LLONG_MAX_VAL << ")\n";
            return;
        }
        f *= i;
    }
    cout << f << "\n";
}

int main() {
    vector<int> tests = {0, 5, 20, 21};
    for (int n : tests) {
        // Căn lề in cho đẹp
        cout << "n = " << n << (n < 10 ? "  => " : " => ");
        solve(n);
    }
    return 0;
}