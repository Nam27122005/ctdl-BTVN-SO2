#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <limits>
#include <iomanip>

using namespace std;

struct Point {
    double x, y;
    string label;
};

// Tập dữ liệu 9 mẫu
vector<Point> TRAIN_DATA = {
    {1.4, 0.2, "Setosa"},     // 1
    {1.3, 0.2, "Setosa"},     // 2
    {1.5, 0.2, "Setosa"},     // 3
    {4.7, 1.4, "Versicolor"}, // 4
    {4.5, 1.5, "Versicolor"}, // 5
    {4.9, 1.5, "Versicolor"}, // 6
    {6.0, 2.1, "Virginica"},  // 7
    {6.3, 1.8, "Virginica"},  // 8
    {6.5, 2.0, "Virginica"}   // 9
};

struct Result {
    string label;
    int index;
    double distance;
};

Result nearest_neighbor(double new_x, double new_y, const vector<Point>& data) {
    // Khởi tạo bằng vô cực theo gợi ý
    double min_sq_dist = numeric_limits<double>::infinity();
    string nearest_label = "";
    int nearest_idx = -1;

    for (int i = 0; i < data.size(); ++i) {
        double sq_dist = pow(new_x - data[i].x, 2) + pow(new_y - data[i].y, 2);
        
        if (sq_dist < min_sq_dist) {
            min_sq_dist = sq_dist;
            nearest_label = data[i].label;
            nearest_idx = i + 1; // Chỉ số từ 1
        }
    }

    return {nearest_label, nearest_idx, sqrt(min_sq_dist)};
}

void run_tests() {
    cout << "--- TEST BAT BUOC K-NN (C++) ---\n";
    vector<pair<double, double>> tests = {
        {4.8, 1.4}, {1.4, 0.2}, {6.1, 2.3}, {5.0, 1.8}
    };

    for (auto pt : tests) {
        Result res = nearest_neighbor(pt.first, pt.second, TRAIN_DATA);
        
        cout << "(" << pt.first << " ; " << pt.second << ") -> " << res.label 
             << " - lang gieng la mau " << res.index << ", khoang cach ";
             
        if (res.distance == 0 || abs(res.distance - 0.1) < 1e-9) {
            cout << res.distance << "\n";
        } else {
            cout << "≈ " << fixed << setprecision(4) << res.distance << "\n";
        }
    }
}

int main() {
    run_tests();
    return 0;
}