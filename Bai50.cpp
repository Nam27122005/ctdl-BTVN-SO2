#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>
#include <windows.h>

using namespace std;

double euclidean_distance_sq(const vector<double>& u, const vector<double>& v) {
    double sum = 0;
    for (size_t i = 0; i < u.size(); ++i) {
        double diff = u[i] - v[i];
        sum += diff * diff;
    }
    return sum;
}

void classify_all(const vector<vector<double>>& train_data, const vector<vector<double>>& test_data) {
    for (const auto& q : test_data) {
        double min_dist = 1e18;
        int best_idx = -1;
        for (size_t i = 0; i < train_data.size(); ++i) {
            double dist = euclidean_distance_sq(q, train_data[i]);
            if (dist < min_dist) {
                min_dist = dist;
                best_idx = i;
            }
        }
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);

    int d = 20;
    int q_count = 1000;
    
    // Khởi tạo hạt giống cố định 42
    mt19937 gen(42);
    uniform_real_distribution<double> dis(0.0, 1.0);

    vector<vector<double>> test_data(q_count, vector<double>(d));
    for (int i = 0; i < q_count; ++i)
        for (int j = 0; j < d; ++j) test_data[i][j] = dis(gen);

    vector<int> sizes = {1000, 10000, 100000};
    vector<double> times;

    cout << left << setw(10) << "n" << setw(15) << "T(n) (s)" << setw(20) << "Tỉ lệ T(10n)/T(n)" << "\n";
    cout << string(45, '-') << "\n";

    for (size_t idx = 0; idx < sizes.size(); ++idx) {
        int n = sizes[idx];
        vector<vector<double>> train_data(n, vector<double>(d));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < d; ++j) train_data[i][j] = dis(gen);

        auto start = chrono::steady_clock::now();
        classify_all(train_data, test_data);
        auto end = chrono::steady_clock::now();

        double elapsed = chrono::duration<double>(end - start).count();
        times.push_back(elapsed);

        if (idx == 0) {
            cout << left << setw(10) << n << setw(15) << fixed << setprecision(4) << elapsed << setw(20) << "-" << "\n";
        } else {
            double ratio = times[idx] / times[idx-1];
            cout << left << setw(10) << n << setw(15) << fixed << setprecision(4) << elapsed << setw(20) << fixed << setprecision(2) << ratio << "\n";
        }
    }
    return 0;
}