#include <iostream>
#include <string>

using namespace std;

int main() {
    // Tối ưu tốc độ nhập/xuất dữ liệu
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    // Trường hợp mảng rỗng (n = 0) hoặc có 1 phần tử (n = 1) -> Luôn coi là đã sắp xếp
    if (n <= 1) {
        if (n == 1) {
            long long x;
            cin >> x;
        }
        cout << "nghiêm ngặt: YES — không giảm: YES\n";
        return 0;
    }

    bool is_strict = true;         // Quy ước 1: Tăng nghiêm ngặt (a_i < a_{i+1})
    bool is_non_decreasing = true; // Quy ước 2: Không giảm (a_i <= a_{i+1})

    long long prev;
    cin >> prev;

    for (int i = 1; i < n; ++i) {
        long long curr;
        cin >> curr;

        // Kiểm tra vi phạm tăng nghiêm ngặt
        if (curr <= prev) {
            is_strict = false;
        }
        // Kiểm tra vi phạm dãy không giảm
        if (curr < prev) {
            is_non_decreasing = false;
        }

        // Thoát sớm (Early Exit) khi cả 2 quy ước đều đã sai
        if (!is_strict && !is_non_decreasing) {
            break; 
        }

        prev = curr;
    }

    string res_strict = is_strict ? "YES" : "NO";
    string res_non_dec = is_non_decreasing ? "YES" : "NO";

    // In kết quả theo đúng định dạng
    cout << "nghiêm ngặt: " << res_strict << " — không giảm: " << res_non_dec << "\n";

    return 0;
}