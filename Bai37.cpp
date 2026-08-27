#include <iostream>
#include <vector>
#include <windows.h> // Thêm thư viện này để cấp quyền đổi bảng mã trên Windows

using namespace std;

void countElements(const vector<int>& arr) {
    int chan = 0, le = 0, am = 0;
    
    // Duyệt mảng 1 lần duy nhất
    for (int x : arr) {
        if (x % 2 == 0) {
            chan++;
        } else {
            le++; 
        }
        
        if (x < 0) {
            am++;
        }
    }
    
    cout << "chẵn " << chan << ", lẻ " << le << ", âm " << am << "\n";
}

int main() {
    // Lệnh này ép Console của Windows hiển thị đúng chuẩn chữ tiếng Việt UTF-8
    SetConsoleOutputCP(CP_UTF8);
    
    // Các test case tự động chạy
    vector<vector<int>> test_cases = {
        {3, -1, 0, 8, -7, 5, -2, 6},
        {0, 0, 0},
        {-2, -4, -6, -8}
    };
    
    for (const auto& test : test_cases) {
        countElements(test);
    }
    
    return 0;
}