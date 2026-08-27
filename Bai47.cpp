#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <iomanip>

using namespace std;

// Cấu trúc lưu trữ dữ liệu
struct DataPoint {
    vector<double> features;
    string label;
};

// Hàm tính khoảng cách Euclid
double euclidean_distance(const vector<double>& a, const vector<double>& b) {
    double sum = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += pow(a[i] - b[i], 2);
    }
    return sqrt(sum);
}

int main() {
    // 1. Dữ liệu tập huấn luyện mẫu (Thay thế bằng code đọc file hoa30.txt của bạn)
    vector<DataPoint> dataset = {
        {{1.2, 3.4}, "Hoa_Hong"},
        {{1.5, 3.1}, "Hoa_Hong"},
        {{8.5, 7.2}, "Hoa_Lan"},
        {{8.0, 7.5}, "Hoa_Lan"}
    };

    // 2. Dữ liệu test mẫu
    vector<vector<double>> test_cases = {
        {1.3, 3.2}, // Dự đoán sẽ là Hoa_Hong
        {8.2, 7.3}  // Dự đoán sẽ là Hoa_Lan
    };

    // 3. Logic tìm kiếm (Giống hệt code trong ảnh của bạn)
    for (const auto& pt : test_cases) {
        double min_dist = 1e9; 
        int best_idx = -1;
        string best_label = "";

        for (size_t i = 0; i < dataset.size(); ++i) {
            double dist = euclidean_distance(pt, dataset[i].features);
            if (dist < min_dist) {
                min_dist = dist;
                best_idx = i;
                best_label = dataset[i].label;
            }
        }

        cout << best_label << " - mau " << best_idx + 1 
             << ", khoang cach " << fixed << setprecision(4) << min_dist << "\n";
    }

    return 0;
}