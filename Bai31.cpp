#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    // Tối ưu tốc độ vào/ra dữ liệu cho n = 10^6
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    long long val;
    cin >> val;

    // Khởi tạo các giá trị bằng phần tử đầu tiên
    long long total_sum = val;
    long long min_val = val;
    long long max_val = val;

    // Duyệt n - 1 phần tử còn lại (O(1) bộ nhớ phụ)
    for (int i = 1; i < n; ++i) {
        cin >> val;
        total_sum += val;
        if (val < min_val) min_val = val;
        if (val > max_val) max_val = val;
    }

    double avg = (double)total_sum / n;

    cout << total_sum << " "
         << fixed << setprecision(4) << avg << " "
         << min_val << " "
         << max_val << "\n";

    return 0;
}