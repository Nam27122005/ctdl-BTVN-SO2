#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

/*
  NHAN XET BAT BUOC:
  Neu bo gioi han n <= 18 va |ai| <= 10, tich cua mang co the vuot qua long long (10^18).
  Khi do bai toan can so nguyen lon. 
  Python va Julia (voi BigInt) tu dong xu ly duoc ma khong can sua code,
  con C++ se bi tran so ngam (im lang) hoac tra ve ranh gioi sai, bat buoc phai dung thu vien ngoai.
*/

// Cach 1: Thuat toan toi uu O(n) thoi gian, O(1) bo nho phu
long long maxProduct_On(const vector<int>& a) {
    if (a.empty()) return 0;
    
    long long max_so_far = a[0];
    long long max_ending_here = a[0];
    long long min_ending_here = a[0];
    
    for (size_t i = 1; i < a.size(); ++i) {
        long long x = a[i];
        
        // Khi gap so am, hoan doi gia tri lon nhat va nho nhat
        if (x < 0) {
            swap(max_ending_here, min_ending_here);
        }
        
        // Cap nhat tich lon nhat va nho nhat tai vi tri i
        // So 0 duoc tu dong xu ly vi max/min voi 0 se cat doan hien tai thanh 0
        max_ending_here = max(x, max_ending_here * x);
        min_ending_here = min(x, min_ending_here * x);
        
        max_so_far = max(max_so_far, max_ending_here);
    }
    return max_so_far;
}

// Cach 2: Thuat toan O(n^2) de doi chieu (Kiem thu tu dong)
long long maxProduct_On2(const vector<int>& a) {
    if (a.empty()) return 0;
    
    long long max_so_far = a[0];
    
    for (size_t i = 0; i < a.size(); ++i) {
        long long current_product = 1;
        for (size_t j = i; j < a.size(); ++j) {
            current_product *= a[j];
            max_so_far = max(max_so_far, current_product);
        }
    }
    return max_so_far;
}

int main() {
    vector<vector<int>> tests = {
        {2, 3, -2, 4},
        {-2, 0, -1},
        {-2, 3, -4},
        {0, -3, 0, -2, 0},
        {-1, -2, -3, 0, 1},
        {2, -5, -2, -4, 3}
    };

    for (const auto& test : tests) {
        cout << "Mang: [";
        for (size_t i = 0; i < test.size(); ++i) {
            cout << test[i] << (i + 1 < test.size() ? ", " : "");
        }
        cout << "]\n";
        
        long long res_On = maxProduct_On(test);
        long long res_On2 = maxProduct_On2(test);
        
        cout << " -> Ket qua O(n):   " << res_On << "\n";
        cout << " -> Doi chieu O(n^2): " << res_On2;
        cout << (res_On == res_On2 ? " (KHOP)" : " (LECH)") << "\n\n";
    }
    return 0;
}